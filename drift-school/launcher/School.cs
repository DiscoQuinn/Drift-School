using System;
using System.IO;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Windows.Forms;
using System.Linq;
using System.Collections.Generic;
using System.Xml.Linq;
using System.Xml;
using System.Diagnostics;
using System.Runtime.InteropServices;
using System.Globalization;

partial class School:Form {
    static string root=AppDomain.CurrentDomain.BaseDirectory;
    static string bin=Path.Combine(root,"bin");
    static string data=Path.Combine(root,@"share\games\speed-dreams-2");
    static string cfg=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),@"speed-dreams-2.settings\config");
    static string book=Path.Combine(root,"Handbook");
    static string config(string file){return Path.Combine(cfg,file);}
    static bool Flag(string name){
        if(name=="maximize-window.txt" && !File.Exists(config(name))) name="desktop-window.txt";
        return !File.Exists(config(name))||File.ReadAllText(config(name)).Trim()!="0";}
    static void Write(string file,string value){Directory.CreateDirectory(cfg);File.WriteAllText(config(file),value);}
    static Color sky=Color.FromArgb(0,184,255),mint=Color.SpringGreen,ink=Color.FromArgb(19,20,24);
    Color[] bands={Color.White,Color.FromArgb(200,0,255),sky,Color.Cyan,mint,Color.OrangeRed};
    Panel area=new Panel();
    Font face(float size,FontStyle style=FontStyle.Regular){return new Font("Arial",size,style,GraphicsUnit.Pixel);}
    Button B(string text,int x,int y,int w,Action act,int h=38){
        Button b=new Button{Text=text,Bounds=new Rectangle(x,y,w,h),ForeColor=Color.White,BackColor=ink,FlatStyle=FlatStyle.Flat,Font=face(16)};
        b.FlatAppearance.BorderColor=Color.FromArgb(65,68,74);b.FlatAppearance.MouseOverBackColor=Color.FromArgb(40,70,84);
        b.Click+=(s,e)=>Try(act);area.Controls.Add(b);return b;
    }
    void Try(Action a){try{a();}catch(Exception e){MessageBox.Show(this,e.Message,"Drift School");}}
    Label L(string text,int x,int y,int w,int h,int size,Color color){
        var l=new Label{Text=text,Bounds=new Rectangle(x,y,w,h),Font=face(size),ForeColor=color,BackColor=Color.Transparent,UseMnemonic=false};
        area.Controls.Add(l);return l;
    }
    void Check(string text,string file,int y){
        var c=new CheckBox{Text=text,Bounds=new Rectangle(565,y,407,34),Font=face(17),Checked=Flag(file),BackColor=Color.Transparent};
        c.CheckedChanged+=(s,e)=>Try(()=>Write(file,c.Checked?"1":"0"));area.Controls.Add(c);
    }
    class LayoutItem {
        public Control control;
        public Rectangle bounds;
        public float size;
        public FontStyle style;
    }
    readonly List<LayoutItem> layout=new List<LayoutItem>();
    float zoom=1;
    void Snapshot(Control parent){
        foreach(Control c in parent.Controls){
            if(parent is TabControl){Snapshot(c);continue;}
            layout.Add(new LayoutItem{control=c,bounds=c.Bounds,size=c.Font.SizeInPoints*96f/72f,style=c.Font.Style});
            if(c is TabControl || c is TabPage)Snapshot(c);
        }
    }
    void FinishPage(){
        // Home has its own painted handbook cover. Only style secondary pages.
        if(!home){
            foreach(Control c in area.Controls){
                var b=c as Button;
                if(b!=null && b.BackColor==ink){
                    bool primary=b.Text=="Next" || b.Text=="Start school" || b.Text=="Continue"
                        || b.Text=="Done" || b.Text.StartsWith("Save",StringComparison.OrdinalIgnoreCase);
                    b.BackColor=primary?Color.Gold:Color.FromArgb(25,36,49);
                    b.ForeColor=primary?Color.Black:Color.White;
                    b.FlatAppearance.BorderColor=primary?Color.Gold:Color.FromArgb(63,83,103);
                    b.FlatAppearance.MouseOverBackColor=primary?Color.Khaki:Color.FromArgb(38,73,92);
                    if(primary || b.Height>=50)b.Font=face(17,FontStyle.Bold);
                }
                var combo=c as ComboBox;
                if(combo!=null){
                    combo.FlatStyle=FlatStyle.Flat;
                    combo.BackColor=Color.FromArgb(23,43,58);combo.ForeColor=Color.Cyan;
                }
            }
        }
        layout.Clear();Snapshot(area);Fit();
    }
    void Fit(){
        if(ClientSize.Width<200||ClientSize.Height<200)return;
        zoom=Math.Min(ClientSize.Width/1020f,ClientSize.Height/670f);
        int w=(int)(1020*zoom),h=(int)(670*zoom);
        area.SuspendLayout();
        area.Bounds=new Rectangle((ClientSize.Width-w)/2,(ClientSize.Height-h)/2,w,h);
        foreach(var it in layout){
            var c=it.control;if(c.IsDisposed)continue;
            var r=it.bounds;
            var old=c.Font;float px=Math.Max(8,it.size*zoom);
            if(Math.Abs(old.SizeInPoints*96/72f-px)>.2f)c.Font=face(px,it.style);
            c.Bounds=new Rectangle((int)(r.X*zoom),(int)(r.Y*zoom),(int)(r.Width*zoom),(int)(r.Height*zoom));
        }
        area.ResumeLayout();area.Invalidate(true);
        if(fitImage!=null)fitImage();
    }
    Action fitImage;
    Timer pulse=new Timer{Interval=55};
    Button activeTab;
    int visited=0,part=-1;
    bool CanAdvance(int step){return step!=0 || visited==15;}
    void StartIntro(){visited=0;part=-1;Intro(0);}
    void ChoosePart(int n){part=n;visited|=1<<n;Intro(0);}
    void ToggleFull(){
        bool full=FormBorderStyle==FormBorderStyle.None;
        WindowState=FormWindowState.Normal;
        FormBorderStyle=full?FormBorderStyle.Sizable:FormBorderStyle.None;
        WindowState=FormWindowState.Maximized;Fit();
    }
    void Clear(string title){
        pulse.Stop();activeTab=null;fitImage=null;layout.Clear();
        StopDevices();
        foreach(Control c in area.Controls.Cast<Control>().ToArray()){
            PictureBox pic=c as PictureBox;if(pic!=null && pic.Image!=null)pic.Image.Dispose();c.Dispose();
        }
        area.BackgroundImage=null;
        L("SpeedHero",21,13,180,43,31,Color.White).Font=face(31,FontStyle.Bold|FontStyle.Italic);
        if(home)L("Learning to Drift   /   "+title,205,22,377,32,18,Color.Silver);
        else L(title.ToUpperInvariant(),210,17,title.StartsWith("Handbook")?380:570,38,23,Color.White).Font=face(23,FontStyle.Bold|FontStyle.Italic);
        if(title!="Launcher" && title!="First drive" && title!="Options")
            B(inSetup?"Back to setup":"Back to launcher",805,12,184,ReturnToMenu);
    }
    void Grid(object sender,PaintEventArgs e){
        var g=e.Graphics;g.ScaleTransform(zoom,zoom);g.SmoothingMode=SmoothingMode.AntiAlias;
        if(!home){
            g.Clear(Color.FromArgb(12,17,24));
            using(var separator=new Pen(Color.FromArgb(57,74,92),1))
                g.DrawLine(separator,21,62,994,62);
            for(int j=0;j<4;j++)
                using(var brush=new SolidBrush(Art.Phase(j)))g.FillRectangle(brush,22+j*42,60,39,4);
            return;
        }
        using(var pen=new Pen(Color.FromArgb(39,42,49))){
            for(int i=-30;i<=30;i++)g.DrawLine(pen,510+i*18,70,510+i*70,680);
            for(int i=0;i<19;i++)g.DrawLine(pen,0,70+i*i*2,1020,70+i*i*2);
        }
        if(!home)return;
        if(cover!=null){
            var clip=new GraphicsPath();clip.AddPolygon(new[]{new Point(0,65),new Point(540,65),new Point(458,670),new Point(0,670)});
            g.SetClip(clip);g.DrawImage(cover,new Rectangle(-24,32,865,670));g.ResetClip();clip.Dispose();
        }else{
            using(var font=face(68,FontStyle.Bold|FontStyle.Italic)){
                g.DrawString("LEARNING\nTO DRIFT",font,Brushes.White,38,182);
            }
            string[] phases={"Setup","Initiation","Control","Exit"};
            using(var f=face(23,FontStyle.Italic))for(int i=0;i<4;i++){
                using(var brush=new SolidBrush(new[]{sky,Color.Cyan,mint,Color.Gold}[i]))g.DrawString(phases[i],f,brush,46,370+37*i);
            }
        }
    }
    bool home;Image cover;
    void Home(){
        home=true;Clear("Launcher");area.Invalidate();
        B("Options",594,12,182,Setup);
        B("Drive the intro",805,12,184,()=>PlayIntro(true));
        string[] labels={"Start school","Handbook","Controls","Graphics","Audio","Workshop"};
        Action[] acts={()=>PlayIntro(Flag("school-intro.txt")),()=>Read(1,-1),ControlsPage,()=>Options(false),()=>Options(true),()=>Launch("Drift-School-Workshop.exe")};
        for(int j=0;j<labels.Length;j++){
            int i=j;var b=B("",551,110+i*63,469,acts[i],60);b.BackColor=Color.Black;b.FlatAppearance.BorderSize=0;
            b.Paint+=(s,e)=>{
                var g=e.Graphics;g.ScaleTransform(zoom,zoom);
                using(var f=face(34,i==0?FontStyle.Italic|FontStyle.Bold:FontStyle.Regular))
                using(var little=face(18))
                using(var brush=new SolidBrush(bands[i])){
                    g.DrawString("0"+(i+1),little,Brushes.Silver,8,23);
                    g.DrawString(labels[i],f,Brushes.White,43,8);
                    int x=56+(int)g.MeasureString(labels[i],f).Width;
                    g.FillPolygon(brush,new[]{new Point(x,43),new Point(x+16,24),new Point(470,24),new Point(470,43)});
                }
            };
        }
        Check("Start at the four-part practice area","school-intro.txt",527);
        Check("Show pedals and steering in the car","student-inputs.txt",568);
        L(BuildVersion+"    /    F11   FULL SCREEN",566,640,400,25,14,Color.Silver);
        Check("Maximize game with window borders","maximize-window.txt",602);
        FinishPage();
    }
    void Page(string title){home=false;Clear(title);area.Invalidate();}
    void PlayIntro(bool driveIntro){Launch("speed-dreams-2.exe",driveIntro);}
    void Launch(string name,bool driveIntro=false){
        string path=Path.Combine(bin,name);
        if(!File.Exists(path))throw new IOException("Extract the complete ZIP before launching.");
        var start=new ProcessStartInfo(path){WorkingDirectory=bin,UseShellExecute=false};
        start.EnvironmentVariables["SCHOOL_DRIVE_INTRO"]=driveIntro?"1":"0";
        StopDevices();
        Process child=Process.Start(start);
        if(name!="speed-dreams-2.exe" || child==null){Close();return;}
        // Keep the initiating window alive until Windows has a visible target.
        // Never reclaim focus from a different app the player switched to.
        area.Enabled=false;
        pulse.Stop();
        var elapsed=Stopwatch.StartNew();
        var launchTimer=new Timer{Interval=50};
        FormClosed+=(s,e)=>{launchTimer.Dispose();child.Dispose();};
        launchTimer.Tick+=(s,e)=>{
            child.Refresh();
            if(child.HasExited || elapsed.ElapsedMilliseconds>30000){Close();return;}
            IntPtr game=child.MainWindowHandle;
            IntPtr active=GetForegroundWindow();
            if(active!=IntPtr.Zero && active!=Handle && active!=game){Close();return;}
            if(game==IntPtr.Zero || active==IntPtr.Zero)return;
            if(active==Handle)SetForegroundWindow(game);
            Close();
        };
        launchTimer.Start();
    }
    [DllImport("user32.dll")] static extern IntPtr GetForegroundWindow();
    [DllImport("user32.dll")] static extern bool SetForegroundWindow(IntPtr window);
    void Play(){Launch("speed-dreams-2.exe");}
    School(){
        AutoScaleMode=AutoScaleMode.None;
        Text="SpeedHero  /  Drift School "+BuildVersion;ClientSize=new Size(1020,670);StartPosition=FormStartPosition.CenterScreen;
        BackColor=Color.Black;ForeColor=Color.White;AutoScroll=false;MinimumSize=new Size(780,540);KeyPreview=true;
        KeyDown+=(s,e)=>{if(e.KeyCode==Keys.F11){e.Handled=true;ToggleFull();}};
        pulse.Tick+=(s,e)=>{if(activeTab!=null&&!activeTab.IsDisposed){
            int v=150+(int)(105*Math.Sin(Environment.TickCount*.006));activeTab.FlatAppearance.BorderColor=Color.FromArgb(v,v,v);
        }};
        area.Size=new Size(1020,670);Controls.Add(area);area.Paint+=Grid;
        if(!File.Exists(spread(1)))book=Path.Combine(cfg,"Handbook");
        if(File.Exists(spread(1)))cover=Image.FromFile(spread(1));
        FormClosed+=(s,e)=>{StopDevices();if(cover!=null)cover.Dispose();pulse.Dispose();};OpenHome();ClientSizeChanged+=(s,e)=>Fit();WindowState=FormWindowState.Maximized;
    }

}
