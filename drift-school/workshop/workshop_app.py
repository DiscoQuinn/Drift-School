"""Drift School native desktop workshop. No browser or local server."""
import argparse, copy, json, math, os, pathlib, sys, tempfile, traceback
import xml.etree.ElementTree as ET
import tkinter as tk
from tkinter import ttk, filedialog, messagebox
TABS=['Tires','Mass','Front suspension','Steering','Rear suspension','Engine','Transmission','Differential']
BASE=pathlib.Path(getattr(sys,'_MEIPASS',pathlib.Path(__file__).parent))
def schema():return json.loads((BASE/'schema.json').read_text())
def native_value(node,unit):
    value=float(node.get('val')); source=node.get('unit','')
    if source==unit:return value
    scales={'m':1,'mm':.001,'cm':.01,'in':.0254,'kg':1,'lbs':.45359237,'Pa':1,'kPa':1000,'bar':100000,'PSI':6894.757293168,'deg':math.pi/180,'rad':1,'%':.01,'':1,'rpm':math.pi/30,'rad/s':1,'N.m':1,'Nm':1,'lbs/in':.45359237/.0254,'N/m':1,'lbs/in/s':.45359237/.0254,'N/m/s':1}
    groups=[{'m','mm','cm','in'},{'kg','lbs'},{'Pa','kPa','bar','PSI'},{'deg','rad'},{'%',''},{'rpm','rad/s'},{'N.m','Nm'},{'lbs/in','N/m'},{'lbs/in/s','N/m/s'}]
    if not any(source in g and unit in g for g in groups):raise ValueError('Unsupported unit conversion: '+source+' to '+unit)
    return value*scales[source]/scales[unit]
def installed_fields(car):
    fields=schema(); missing=[]
    if not car or not pathlib.Path(car).is_file():return fields,['No installed car XML selected; using recorded baseline fallbacks.']
    root=ET.parse(car).getroot()
    for f in fields:
        e=root
        for part in f['path'].split('/'):
            e=next((n for n in e.findall('section') if n.get('name')==part),None) if e is not None else None
        n=next((n for n in e.findall('attnum') if n.get('name')==f['key']),None) if e is not None else None
        if n is None:missing.append(f['path']+'/'+f['key']);continue
        try:
            value=native_value(n,f['unit'])
            if not math.isfinite(value):raise ValueError('Nonfinite installed value')
            f['value']=value
        except ValueError as ex:missing.append(f['path']+'/'+f['key']+': '+str(ex))
    return fields,missing

def validate_project(values,original):
    if not isinstance(values,list) or len(values)!=len(original):raise ValueError('Project schema does not match this version.')
    result=copy.deepcopy(original)
    for f,v in zip(result,values):
        if (v.get('path'),v.get('key'),v.get('unit'))!=(f['path'],f['key'],f['unit']):raise ValueError('Project fields or units differ.')
        n=v.get('value')
        if isinstance(n,bool) or not isinstance(n,(float,int)) or not math.isfinite(n) or not f['min']<=n<=f['max']:raise ValueError('Invalid value for '+f['key'])
        f['value']=n
    return result

def preset_xml(current,original):
    current=validate_project(current,original)
    root=ET.Element('params',name='Workshop'); values=ET.SubElement(root,'section',name='Values')
    for i,(f,o) in enumerate(zip(current,original)):
        if f['value']==o['value']:continue
        row=ET.SubElement(values,'section',name=str(i))
        for name in ['path','key','unit']:ET.SubElement(row,'attstr',name=name,val=f[name])
        ET.SubElement(row,'attnum',name='value',val=format(f['value'],'.12g'))
    ET.indent(root);return ET.tostring(root,encoding='utf-8',xml_declaration=True)

def atomic_write(path,data):
    path=pathlib.Path(path);path.parent.mkdir(parents=True,exist_ok=True)
    fd,tmp=tempfile.mkstemp(prefix='.workshop-',suffix='.tmp',dir=path.parent)
    try:
        with os.fdopen(fd,'wb') as out:out.write(data)
        os.replace(tmp,path)
    finally:
        if os.path.exists(tmp):os.unlink(tmp)

class Workshop:
    def __init__(self,root,car='',profile=''):
        self.root=root;root.title('SpeedHero Drift School / Car Workshop');root.geometry('1280x850');root.minsize(960,680)
        self.original,self.missing=installed_fields(car);self.current=copy.deepcopy(self.original);self.car=car;self.profile=profile;self.wheel=tk.StringVar(value='Front Right Wheel');self.value=tk.StringVar();self.info=tk.StringVar();self.status=tk.StringVar(value='Installed baseline: '+car if car else 'Recorded baseline fallback — select installed car XML before tuning.')
        root.configure(background='#10141b')
        style=ttk.Style(root)
        style.theme_use('clam')
        style.configure('.',background='#151b24',foreground='#eef4fa')
        style.configure('TButton',background='#27303c',padding=4)
        style.map('TButton',background=[('active','#185879')])
        style.configure('TNotebook.Tab',background='#27303c',padding=(7,5))
        style.map('TNotebook.Tab',background=[('selected','#185879')],foreground=[('selected','#83f9ce')])
        for widget in ('Treeview','TEntry','TCombobox'):
            style.configure(widget,fieldbackground='#ffffff',background='#ffffff',foreground='#151b24')
        style.map('Treeview',background=[('selected','#185879')],foreground=[('selected','#ffffff')])
        style.configure('Treeview.Heading',background='#27303c',foreground='#ffffff')
        style.configure('Mission.TLabel',foreground='#83f9ce',font=('Arial',12,'bold italic'))
        ttk.Label(root,text='SpeedHero    /    Car Workshop',style='Mission.TLabel').pack(anchor='w',padx=12,pady=(7,0))
        toolbar=ttk.Frame(root,padding=6);toolbar.pack(fill='x')
        for name,fn in [('Open car XML',self.open_car),('Skins',self.open_skins),('Save project',self.save_project),('Load project',self.load_project),('Revert all',self.revert),('Apply preset',self.apply),('Restore original',self.restore)]:ttk.Button(toolbar,text=name,command=lambda fn=fn:self.safe(fn)).pack(side='left',padx=3)
        selector=ttk.Combobox(root,textvariable=self.wheel,values=['Front Right Wheel','Front Left Wheel','Rear Right Wheel','Rear Left Wheel'],state='readonly',width=20);selector.pack(anchor='w',padx=12);selector.bind('<<ComboboxSelected>>',lambda e:self.draw('Tires'))
        ttk.Label(root,textvariable=self.status,wraplength=895).pack(fill='x',padx=12)
        ttk.Label(root,text='Gray = installed original   •   Teal = edited   |   Applying/restoring requires restarting the game and starting a new lesson.').pack(fill='x',padx=12,pady=5)
        self.notebook=ttk.Notebook(root);self.notebook.pack(fill='both',expand=True,padx=10,pady=5);self.views={}
        for name in TABS:
            frame=ttk.Frame(self.notebook,padding=10);self.notebook.add(frame,text=name)
            pane=ttk.Panedwindow(frame,orient='horizontal');pane.pack(fill='both',expand=True)
            left=ttk.Frame(pane);right=ttk.Frame(pane);pane.add(left,weight=1);pane.add(right,weight=1)
            tree=ttk.Treeview(left,columns=('value','original','unit'),show='tree headings',selectmode='browse');tree.heading('#0',text='Native parameter');tree.column('#0',width=310);tree.heading('value',text='Edited');tree.column('value',width=90);tree.heading('original',text='Original');tree.column('original',width=90);tree.heading('unit',text='Unit');tree.column('unit',width=80)
            scroll=ttk.Scrollbar(left,orient='vertical',command=tree.yview);tree.configure(yscrollcommand=scroll.set);scroll.pack(side='right',fill='y');tree.pack(fill='both',expand=True)
            tree.bind('<<TreeviewSelect>>',lambda e,n=name:self.select(n))
            canvas=tk.Canvas(right,bg='white',highlightthickness=0);canvas.pack(fill='both',expand=True);canvas.bind('<Configure>',lambda e,n=name:self.draw(n))
            caption=ttk.Label(right,text='',wraplength=365,justify='left');caption.pack(fill='x',pady=8)
            self.views[name]=(tree,canvas,caption)
        editor=ttk.Frame(root,padding=10);editor.pack(fill='x');ttk.Label(editor,textvariable=self.info).pack(side='left',fill='x',expand=True);ttk.Entry(editor,textvariable=self.value,width=14).pack(side='left');ttk.Button(editor,text='Set selected value',command=lambda:self.safe(self.edit)).pack(side='left',padx=8)
        self.notebook.bind('<<NotebookTabChanged>>',lambda e:self.select(self.tab()))
        self.refresh()
    def tab(self):return TABS[self.notebook.index('current')]
    def safe(self,fn):
        try:fn()
        except Exception as ex:messagebox.showerror('Car Workshop',str(ex),parent=self.root)
    def refresh(self):
        for tab,(tree,canvas,caption) in self.views.items():
            selected=tree.selection();tree.delete(*tree.get_children())
            for i,f in enumerate(self.current):
                if f['tab']==tab:tree.insert('', 'end',iid=str(i),text=f['path']+' / '+f['key'],values=(format(f['value'],'.7g'),format(self.original[i]['value'],'.7g'),f['unit'] or 'ratio'))
            if selected and tree.exists(selected[0]):tree.selection_set(selected[0])
            self.draw(tab)
        self.select(self.tab())
    def select(self,tab):
        ids=self.views[tab][0].selection()
        if not ids:self.info.set('Select a parameter to edit.');return
        f=self.current[int(ids[0])];self.value.set(str(f['value']));text=f"{f['key']} • range {f['min']} to {f['max']} {f['unit']}"
        if f['key']=='spring' and 'Suspension' in f['path']:
            rate=f['value']*.45359237/25.4*self.get(self.current,f['path'],'bellcrank')**2;text+=f' • wheel rate {rate:.2f} N/mm = {rate/9.80665:.2f} kgf/mm'
        if f['tab']=='Engine' and f['key']=='Tq':text+=f" at {(int(f['path'].split('/')[-1])-1)*500} RPM"
        self.info.set(text)
    def edit(self):
        ids=self.views[self.tab()][0].selection()
        if not ids:raise ValueError('Select a parameter first.')
        i=int(ids[0]);n=float(self.value.get());f=self.current[i]
        if not math.isfinite(n) or not f['min']<=n<=f['max']:raise ValueError('Outside this parameter’s allowed editor range.')
        f['value']=n;self.refresh()
    @staticmethod
    def get(a,p,k):return next((f['value'] for f in a if f['path']==p and f['key']==k),0)
    def draw(self,tab):
        _,c,caption=self.views[tab];c.delete('all');w=max(c.winfo_width(),480);h=max(c.winfo_height(),360)
        def line(points,color,xrange,yrange,top=45,bottom=None):
            bottom=bottom or h-45;x0,x1=xrange;y0,y1=yrange
            coords=[v for x,y in points for v in (55+(w-80)*(x-x0)/(x1-x0),bottom-(bottom-top)*(y-y0)/(y1-y0))]
            if len(coords)>=4:c.create_line(*coords,fill=color,width=2)
        def axes(xlabel,ylabel,top=45,bottom=None):
            bottom=bottom or h-45;c.create_line(55,top,55,bottom,w-25,bottom,fill='#6b7580');c.create_text(w/2,bottom+18,text=xlabel);c.create_text(8,top,text=ylabel,anchor='nw')
        for a,color in [(self.original,'#87949c'),(self.current,'#00848a')]:
            if tab=='Tires':
                p=self.wheel.get();C=2-2*math.asin(min(1,self.get(a,p,'dynamic friction')/100))/math.pi;B=self.get(a,p,'stiffness')/C
                def force(s):return math.sin(C*math.atan(B*s*.3+.7*math.atan(B*s)))
                mid=h/2
                line([(i*.225,force(math.sin(math.radians(i*.225)))) for i in range(201)],color,(0,45),(0,1),45,mid-35)
                line([(i*.5,force(i/200)) for i in range(201)],color,(0,100),(0,1),mid+35,h-45)
                if a is self.current:axes('Slip angle 0–45°','0–1',45,mid-35);axes('Driving/braking slip 0–100%','0–1',mid+35,h-45)
                text=p+': shared native static shape, pure lateral and longitudinal views. Omits mu/load/surface/thermal/camber/skill scaling. No independent curves or measured validation.'
            elif tab=='Engine':
                line([((int(f['path'].split('/')[-1])-1)*500,f['value']) for f in a if f['tab']=='Engine' and f['key']=='Tq'],color,(0,8000),(0,1000));axes('RPM 0–8000','Nm 0–1000');text='Existing 500 RPM torque points. Limiter separate; this is engine source torque, not delivered wheel torque.'
            elif tab=='Transmission':
                line([(int(f['path'].split('/')[-1]),f['value']) for f in a if f['tab']==tab],color,(1,6),(0,6));axes('Forward gear 1–6','Ratio 0–6');text='Six native forward ratios; final drive is on Differential tab.'
            elif tab=='Differential':
                lock=self.get(a,'Rear Differential','locking input torque');line([(t,1-math.exp(-(t/lock)**2) if t>0 else 0) for t in range(-1000,1001,10)],color,(-1000,1000),(0,1));axes('Input torque −1000…+1000 Nm','Rate 0–1');text='Native LSD positive-drive engagement factor; not mechanical lock percentage. OPEN/LSD/LOCKED remains selectable in game Test Settings. No invented preload/ramp model.'
            elif tab=='Mass':
                c.create_rectangle(65,h*.35,w-45,h*.75,outline=color,width=2);x=65+(w-110)*(1-self.get(a,'Car','front-rear weight repartition'));y=h*.75-self.get(a,'Car','GC height')*h*.3;c.create_oval(x-6,y-6,x+6,y+6,fill=color,outline=color);text='Side schematic of native static weight distribution and CG height. Dry car mass excludes fuel. Not a moving CG or yaw-centre prediction.'
            else:
                end='Rear' if tab.startswith('Rear') else 'Front'
                for side in ['Right','Left']:
                    p=end+' '+side+' Wheel';x=w/2+self.get(a,p,'ypos')*w*.25;y=h*.65-self.get(a,p,'ride height')*.4;ang=math.radians(self.get(a,p,'toe' if tab=='Steering' else 'camber'));dx=45*math.sin(ang);dy=45*math.cos(ang);c.create_line(x-dx,y-dy,x+dx,y+dy,fill=color,width=10)
                rc=self.get(a,end+' Axle','roll center height');x=w/2;y=h*.65-rc*h*.3;c.create_oval(x-5,y-5,x+5,y+5,outline=color,width=2)
                text='Native scalar schematic only. No pivot/KPI/camber-gain solver exists. Wheel lateral positions, alignment, ride height and roll-centre marker shown; not predicted suspension geometry.'
        caption.configure(text=text)
    def open_skins(self):
        if not self.car:
            raise ValueError("Open the installed ZEE car XML first.")
        from skins import SkinWindow
        if getattr(self, "skin_window", None) and self.skin_window.root.winfo_exists():
            self.skin_window.root.lift()
            return
        self.skin_window = SkinWindow(self.root, self.car, self.folder())

    def open_car(self):
        p=filedialog.askopenfilename(title='Select installed school Z35 XML',filetypes=[('Car XML','*.xml')])
        if not p:return
        original,missing=installed_fields(p);self.original=original;self.current=copy.deepcopy(original);self.car=p;self.missing=missing;self.status.set(f'Installed car: {p} • {len(missing)} fallback fields');self.refresh()
    def save_project(self):
        p=filedialog.asksaveasfilename(defaultextension='.json',initialfile='workshop-project.json')
        if p:atomic_write(p,json.dumps(self.current,indent=2).encode())
    def load_project(self):
        p=filedialog.askopenfilename(filetypes=[('Workshop project','*.json')])
        if p:self.current=validate_project(json.loads(pathlib.Path(p).read_text()),self.original);self.refresh()
    def revert(self):self.current=copy.deepcopy(self.original);self.refresh()
    def folder(self):
        if self.profile:return pathlib.Path(self.profile)
        p=filedialog.askdirectory(title='Choose Drift School profile folder')
        if not p:raise ValueError('No profile folder chosen.')
        self.profile=p;return pathlib.Path(p)
    def apply(self):
        p=self.folder()/'workshop-active.xml';data=preset_xml(self.current,self.original);atomic_write(p,data);self.status.set('Saved '+str(p)+' — restart game and begin a new lesson.');messagebox.showinfo('Preset saved','Restart the game and start a new lesson to use these settings.',parent=self.root)
    def restore(self):
        p=self.folder()/'workshop-active.xml'
        if p.exists():p.unlink()
        self.revert();self.status.set('Active preset removed. Restart game to restore original settings.')

def self_test(args):
    original=schema();edited=copy.deepcopy(original);edited[0]['value']=1400
    xml=ET.fromstring(preset_xml(edited,original));assert len(xml.find('section'))==1
    edited[0]['value']=float('nan')
    try:validate_project(edited,original)
    except ValueError:pass
    else:raise AssertionError('Nonfinite project accepted')
    assert abs(native_value(ET.fromstring('<attnum val="245" unit="mm"/>'),'m')-.245)<1e-12
    with tempfile.TemporaryDirectory() as d:
        p=pathlib.Path(d)/'workshop-active.xml';atomic_write(p,b'first');atomic_write(p,b'second');assert p.read_bytes()==b'second'
    root=tk.Tk();root.withdraw();app=Workshop(root,args.car,args.profile)
    for n in TABS:app.draw(n)
    root.update_idletasks();root.destroy()
    if args.car:
        from skins import self_test as test_skins
        test_skins(args.car)
    from replay import Replay, load_log, sample_index, drift
    import gzip
    with tempfile.TemporaryDirectory() as folder:
        log=pathlib.Path(folder)/'sample.csv.gz'
        with gzip.open(log,'wt') as f:
            f.write('# test metadata\nsim_s,x_m,y_m,body_heading_rad,vx_body_m_s,vy_body_m_s,throttle,brake,steer_cmd\n0,0,0,0,10,10,0.4,0,0.1\n0.01,0.1,0.1,0,10,10,0.5,0,0.2\n')
        rows,meta=load_log(log);assert len(rows)==2 and abs(drift(rows[0])-45)<1e-9
        assert sample_index([0,.01],.005)==0 and sample_index([0,.01],10)==1
        root=tk.Tk();root.withdraw();viewer=Replay(root,path=str(log));viewer.draw();viewer.step(1);assert viewer.pos.get()==.01
        viewer.step(-1);assert viewer.pos.get()==0;root.update_idletasks();root.destroy()


def main():
    p=argparse.ArgumentParser();p.add_argument('--car',default='');p.add_argument('--profile',default='');p.add_argument('--self-test',action='store_true');p.add_argument('--result-file',default='');p.add_argument('--replay',action='store_true');p.add_argument('--log',default='');p.add_argument('--skills',action='store_true');args=p.parse_args()
    if not args.car and getattr(sys,'frozen',False):
        package=pathlib.Path(sys.executable).parent.parent
        candidates=list(package.glob('**/cars/models/sc-kanagawa-z35gts/sc-kanagawa-z35gts.xml'))
        if candidates:args.car=str(candidates[0])
    if args.self_test:
        try:self_test(args);result={'passed':True,'checks':'8 workshop render paths, replay render/load/seek, installed livery model render and PNG import/delete, sample timing, angle units, validation and atomic overwrite'}
        except Exception:result={'passed':False,'error':traceback.format_exc()}
        if args.result_file:pathlib.Path(args.result_file).write_text(json.dumps(result,indent=2))
        return 0 if result['passed'] else 1
    if args.skills:
        from skills_tree import SkillsTree
        root=tk.Tk()
        SkillsTree(root,args.profile)
        root.mainloop()
        return 0
    if args.replay:
        from replay import Replay
        root=tk.Tk();Replay(root,args.profile,args.log);root.mainloop();return 0
    root=tk.Tk();app=Workshop(root,args.car,args.profile)
    if app.missing:app.status.set(app.status.get()+f' • {len(app.missing)} baseline fallback fields')
    root.mainloop();return 0
if __name__=='__main__':sys.exit(main())

