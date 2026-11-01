"""Read-only native 2D telemetry replay. Samples are held, never physics re-simulated."""
import bisect, csv, gzip, math, pathlib, time
import tkinter as tk
from tkinter import ttk, filedialog, messagebox
REQUIRED=('sim_s','x_m','y_m','body_heading_rad','vx_body_m_s','vy_body_m_s','throttle','brake','steer_cmd')
OPTIONAL=('gear','drift_rad','travel_valid','handbrake','throttle_mapped','throttle_axis_valid','driver_request_deg','driver_offset_deg','road_baseline_deg','steering_mode','setting0','setting1','rear_diff_type','temp_grip_mode','FR_angle_rad','FL_angle_rad','RR_angle_rad','RL_angle_rad')

def load_log(path):
    opener=gzip.open if str(path).lower().endswith('.gz') else open
    rows=[];metadata=[];expanded=0
    def lines(f):
        nonlocal expanded
        for line in f:
            expanded+=len(line)
            if expanded>128*1024*1024:raise ValueError('Expanded log exceeds 128 MB safety limit.')
            if line.startswith('#'):
                if len(metadata)<8:metadata.append(line.strip())
            elif line.strip():yield line
    with opener(path,'rt',encoding='utf-8-sig',newline='') as f:
        reader=csv.DictReader(lines(f))
        if not reader.fieldnames or any(k not in reader.fieldnames for k in REQUIRED):
            raise ValueError('Not a supported Drift School driving CSV: missing pose, time or input columns.')
        for n,row in enumerate(reader):
            if n>=300000:raise ValueError('Log exceeds 300,000 samples.')
            d={}
            for k in REQUIRED+OPTIONAL:
                try:v=float(row[k])
                except (KeyError,ValueError,TypeError):v=math.nan
                if k in REQUIRED and not math.isfinite(v):raise ValueError(f'Invalid {k} at data row {n+1}.')
                d[k]=v
            if rows and d['sim_s']<=rows[-1]['sim_s']:raise ValueError('Sample times must increase; log contains a restart or duplicate time.')
            rows.append(d)
    if len(rows)<2:raise ValueError('At least two samples are needed.')
    return rows,metadata

def sample_index(times,t):return max(0,min(len(times)-1,bisect.bisect_right(times,t)-1))
def drift(d):
    if math.hypot(d['vx_body_m_s'],d['vy_body_m_s'])<.5:return None
    return math.degrees(math.atan2(d['vy_body_m_s'],d['vx_body_m_s']))
def body_view_delta(dx,dy,heading):
    """World displacement to nose-up screen units: right positive, down positive."""
    forward=dx*math.cos(heading)+dy*math.sin(heading)
    left=-dx*math.sin(heading)+dy*math.cos(heading)
    return -left,-forward

def label(v,fmt='.1f'):return format(v,fmt) if math.isfinite(v) else '--'

class Replay:
    def __init__(self,root,profile='',path=''):
        self.root=root;self.profile=profile;self.rows=[];self.times=[];self.playing=False;self.last=time.monotonic();self.seeking=False
        root.title('Drift School — Telemetry Replay V25.1');root.geometry('1100x800');root.minsize(900,700)
        top=ttk.Frame(root);top.pack(fill='x',padx=10,pady=6)
        ttk.Button(top,text='Open driving log (.csv.gz)',command=self.open).pack(side='left')
        self.name=tk.StringVar(value='Read-only top-down replay • open a saved log');ttk.Label(top,textvariable=self.name).pack(side='left',padx=12)
        controls=ttk.Frame(root);controls.pack(fill='x',padx=10)
        self.button=ttk.Button(controls,text='Play',command=self.toggle);self.button.pack(side='left')
        for text,delta in [('-5 s',-5),('-1 sample',-1),('+1 sample',1),('+5 s',5)]:
            ttk.Button(controls,text=text,command=lambda d=delta:self.step(d)).pack(side='left',padx=3)
        self.rate=tk.StringVar(value='1');ttk.Label(controls,text='Speed').pack(side='left',padx=5)
        ttk.Combobox(controls,textvariable=self.rate,values=['0.1','0.25','0.5','1','2'],state='readonly',width=5).pack(side='left')
        self.zoom=tk.StringVar(value='30');ttk.Label(controls,text='View width (m)').pack(side='left',padx=5)
        ttk.Combobox(controls,textvariable=self.zoom,values=['30','50','80','120','200'],state='readonly',width=5).pack(side='left')
        self.clock=tk.StringVar();ttk.Label(root,textvariable=self.clock).pack(anchor='w',padx=12)
        self.pos=tk.DoubleVar(value=0);self.slider=ttk.Scale(root,variable=self.pos,from_=0,to=1,command=self.scrub);self.slider.pack(fill='x',padx=12)
        self.slider.bind('<ButtonPress-1>',lambda e:self.pause())
        self.canvas=tk.Canvas(root,bg='#101b28',highlightthickness=0);self.canvas.pack(fill='both',expand=True,padx=10,pady=5)
        ttk.Label(root,text='Recorded pose / inputs, NOT original gameplay video. Car nose is locked up. Gold = body travel; white = nose / wheels.').pack(anchor='w',padx=12)
        ttk.Label(root,text='Body drift = travel direction relative to body; individual tire slip is different. Near standstill: angle unavailable.').pack(anchor='w',padx=12)
        self.status=tk.StringVar(value='No additional replay recording file is required. The CSV is the replay source.');ttk.Label(root,textvariable=self.status).pack(anchor='w',padx=12,pady=5)
        self.canvas.bind('<Configure>',lambda e:self.draw())
        root.bind('<space>',lambda e:self.toggle());root.bind('<Left>',lambda e:self.step(-1));root.bind('<Right>',lambda e:self.step(1))
        root.after(30,self.tick)
        if path:self.load(path)
    def open(self):
        self.pause();p=filedialog.askopenfilename(initialdir=str(pathlib.Path(self.profile)/'telemetry') if self.profile else None,filetypes=[('Driving logs','*.csv.gz *.csv'),('All files','*.*')])
        if p:self.load(p)
    def load(self,path):
        self.pause()
        try:rows,metadata=load_log(path)
        except Exception as e:messagebox.showerror('Cannot open replay',str(e),parent=self.root);return
        self.rows=rows;self.times=[r['sim_s'] for r in rows];self.slider.configure(from_=self.times[0],to=self.times[-1]);self.pos.set(self.times[0]);self.name.set(pathlib.Path(path).name)
        gaps=sum(b-a>.025 for a,b in zip(self.times,self.times[1:]));self.status.set(f'{len(rows):,} samples • {self.times[-1]-self.times[0]:.2f} s • {gaps} gaps >25 ms • samples held without interpolation • no physics re-simulation');self.draw()
    def pause(self):self.playing=False;self.button.configure(text='Play')
    def toggle(self):
        if not self.rows:return
        if self.pos.get()>=self.times[-1]:self.pos.set(self.times[0])
        self.playing=not self.playing;self.button.configure(text='Pause' if self.playing else 'Play');self.last=time.monotonic()
    def step(self,d):
        if not self.rows:return
        self.pause();i=sample_index(self.times,self.pos.get())
        t=self.times[max(0,min(len(self.times)-1,i+d))] if abs(d)==1 else self.pos.get()+d
        self.pos.set(max(self.times[0],min(self.times[-1],t)));self.draw()
    def scrub(self,_=None):self.draw()
    def tick(self):
        now=time.monotonic();dt=now-self.last;self.last=now
        if self.playing and self.rows:
            self.pos.set(min(self.times[-1],self.pos.get()+min(dt,.25)*float(self.rate.get())))
            if self.pos.get()>=self.times[-1]:self.pause()
        self.draw();self.root.after(30,self.tick)
    def draw(self):
        c=self.canvas;c.delete('all');w=c.winfo_width();h=c.winfo_height()
        if not self.rows:return
        i=sample_index(self.times,self.pos.get());d=self.rows[i];t=d['sim_s'];beta=drift(d)
        gap=i+1<len(self.times) and self.times[i+1]-t>.025 and self.pos.get()-t>.025
        self.clock.set(f'Simulation {t:.3f} s | elapsed {t-self.times[0]:.3f} s | sample {i+1:,}/{len(self.rows):,}'+(' | GAP: holding last recorded sample' if gap else ''))
        # Body-locked camera: local forward is always screen up, left screen left.
        vw=max(350,w*.64);cx=vw/2;cy=h/2;scale=vw/float(self.zoom.get())
        heading=d['body_heading_rad']
        def xy(x,y):
            sx,sy=body_view_delta(x-d['x_m'],y-d['y_m'],heading)
            return cx+sx*scale,cy+sy*scale
        for offset in range(-100,101,10):
            x,y=cx+offset*scale,cy+offset*scale;c.create_line(x,0,x,h,fill='#23364b');c.create_line(0,y,vw,y,fill='#23364b')
        start=bisect.bisect_left(self.times,t-8);pts=[]
        for r in self.rows[start:i+1:3]:pts.extend(xy(r['x_m'],r['y_m']))
        if len(pts)>=4:c.create_line(*pts,fill='#45bad4',width=2)
        def local(x,y):return cx-y*scale,cy-x*scale
        poly=[]
        for p in [(2.3,.9),(2.3,-.9),(-2.3,-.9),(-2.3,.9)]:poly.extend(local(*p))
        c.create_polygon(*poly,fill='#425773',outline='white',width=2);c.create_line(*local(0,0),*local(4,0),fill='white',width=2,arrow='last')
        for n,x,y in [('FR',1.4,-.85),('FL',1.4,.85),('RR',-1.3,-.85),('RL',-1.3,.85)]:
            a=d[n+'_angle_rad'];a=a if math.isfinite(a) else 0
            c.create_line(*local(x-.5*math.cos(a),y-.5*math.sin(a)),*local(x+.5*math.cos(a),y+.5*math.sin(a)),fill='#78e2ff',width=4)
        vx=d['vx_body_m_s'];vy=d['vy_body_m_s'];v=math.hypot(vx,vy)
        if v>=.5:c.create_line(cx,cy,*local(6*vx/v,6*vy/v),fill='#ffd166',width=3,arrow='last')
        c.create_text(12,15,anchor='nw',text='NOSE UP • last 8 s path\nCar outline schematic; recorded wheel headings',fill='#b6c8da')
        px=vw+15;c.create_rectangle(vw,0,w,h,fill='#182536',outline='')
        def text(y,s,color='white',size=12):c.create_text(px,y,anchor='nw',text=s,fill=color,font=('Segoe UI',size))
        text(12,'BODY DRIFT',size=13);text(35,'--' if beta is None else f'{abs(beta):.1f}° '+('left' if beta>=0 else 'right'), '#ff9a60' if beta is not None and abs(beta)>45 else '#ffd166',23)
        text(78,f'{v*3.6:.1f} km/h • gear {label(d.get("gear",math.nan),".0f")}' if 'gear' in d else f'{v*3.6:.1f} km/h')
        for y,key,title,col in [(115,'throttle','Delivered throttle','#71db91'),(170,'throttle_mapped','Driver mapped throttle','#99baff'),(225,'brake','Foot brake','#ef786e'),(280,'handbrake','Handbrake','#d5a3ed')]:
            val=d[key];available=math.isfinite(val) and not(key=='throttle_mapped' and d['throttle_axis_valid']!=1)
            text(y,title+(' '+f'{100*val:.0f}%' if available else ' --'))
            c.create_rectangle(px,y+25,w-15,y+41,fill='#344459',outline='')
            if available:c.create_rectangle(px,y+25,px+max(0,min(1,val))*max(0,w-15-px),y+41,fill=col,outline='')
        text(340,f'Steer command {d["steer_cmd"]:+.3f}\nDriver offset {label(d["driver_offset_deg"])}°\nRoad baseline {label(d["road_baseline_deg"])}°\nFront wheels FR {label(math.degrees(d["FR_angle_rad"]))}°\n                       FL {label(math.degrees(d["FL_angle_rad"]))}°')
        mode={0:'ORIGINAL',1:'NEW',2:'DIRECT',3:'legacy'}.get(d['steering_mode'],'--')
        diff={0:'NONE',1:'LOCKED',2:'OPEN',3:'LSD'}.get(d['rear_diff_type'],'--')
        text(460,f'Road gain {label(d["setting0"])}\nResponse {label(d["setting1"],".0f")} ms\nSteering {mode} • diff {diff}')
