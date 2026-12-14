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

class School:Form {
    static string root=AppDomain.CurrentDomain.BaseDirectory;
    static string bin=Path.Combine(root,"bin");
    static string data=Path.Combine(root,@"share\games\speed-dreams-2");
    static string cfg=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments),@"speed-dreams-2.settings\config");
    static string book=Path.Combine(root,"Handbook");
    static string config(string file){return Path.Combine(cfg,file);}
    static bool Flag(string name){return !File.Exists(config(name))||File.ReadAllText(config(name)).Trim()!="0";}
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
        L("Learning to Drift   /   "+title,205,22,544,32,18,Color.Silver);
        if(title!="Launcher")B("Back to launcher",805,12,184,Home);
    }
    void Grid(object sender,PaintEventArgs e){
        var g=e.Graphics;g.ScaleTransform(zoom,zoom);g.SmoothingMode=SmoothingMode.AntiAlias;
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
        B("Preview intro",805,12,184,StartIntro);
        string[] labels={"Start school","Handbook","Controls","Graphics","Audio","Workshop"};
        Action[] acts={()=>{if(Flag("school-intro.txt"))StartIntro();else Play();},()=>Read(1,-1),ControlsPage,()=>Options(false),()=>Options(true),()=>Launch("Drift-School-Workshop.exe")};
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
        Check("Show student introduction on launch","school-intro.txt",527);
        Check("Show pedals and steering in the car","student-inputs.txt",568);
        L("V37    /    F11   FULL SCREEN",566,640,400,25,14,Color.Silver);
        Check("Borderless game window at desktop size","desktop-window.txt",602);
        FinishPage();
    }
    void Page(string title){home=false;Clear(title);area.Invalidate();}
    void Launch(string name){
        string path=Path.Combine(bin,name);
        if(!File.Exists(path))throw new IOException("Extract the complete ZIP before launching.");
        StopDevices();Process.Start(new ProcessStartInfo(path){WorkingDirectory=bin});Close();
    }
    void Play(){Launch("speed-dreams-2.exe");}
    string[] titles={"Four parts of a drift","Donuts","Figure 8s","Full Corner","Manji","Skills Tree","Your coach"};
    string[] tips={
        "Open each of the four coloured tabs below. Look for how one part sets up the next.",
        "Set up and initiate an endless donut around a cone. This exercise teaches you how to balance the throttle and steering to maintain an infinite drift.",
        "Link two donuts. Look past the centre to the next cone. The exit from one circle sets up the other. Feel for the moment the car changes direction.",
        "Set up on the outside. Initiate before the bend, carry the slide past the apex and open the steering as you return to grip.",
        "Manji lets you learn the rhythm of multiple transitions between left and right drifts. The focus is on perfecting the transition from one drift into the next.",
        "Start with Donuts to learn balance. Link two circles in Figure 8s. Then carry a drift through Full Corner or practise repeated changes of direction in Manji.",
        "Free-roam on the Skid Pad. Choose a station and turn the coach on before your approach. Use the on-screen button or your mapped Coach key."};
    string[] coach={"Each tab opens the matching handbook spread.","Can you keep the circle the same size in both directions?","Point out where one drift feeds into the next.","Walk the line with your coach and pick your exit.","Can you carry the same momentum into each catch without rushing the next switch?","Pass with 8/10 or better. Five consecutive passes on the same variation earn its gold sticker. Check your progress in Skills Tree.","The left side covers Setup, Initiation, Control and Exit. Think about the question and try one change. The right side shows your run data. A 10/10 celebrates what worked."};
    string[] parts={"Setup","Initiation","Control","Exit"};
    string[] lessons={
        "How will you approach? Choose a line into the corner and decide how much momentum to bring with you.",
        "How will you break rear traction? Compare an acceleration entry like a clutch kick with a deceleration entry like the handbrake.",
        "Catch the rear with countersteer. Balance throttle and steering to keep the car on the arc you chose.",
        "Let grip return as the steering unwinds, or use the exit to set up the next drift."};
    int[] pages={8,9,13,14};
    Color[] phaseColors={sky,Color.Cyan,mint,Color.Gold};
    int[] refs={7,15,16,0,0,0,0};
    string spread(int n){return Path.Combine(book,"book-"+n.ToString("00")+".jpg");}
    string introPath(int step){
        if(step==0&&part>=0)return spread(pages[part]);
        return step<3?spread(refs[step]):Path.Combine(book,new[]{"corner.png","manji.png","skills.png"}[step-3]);
    }
    void ZoomArt(string file){
        using(var viewer=new Form{Text="Click to zoom  /  Esc to return",BackColor=Color.Black,KeyPreview=true,WindowState=FormWindowState.Maximized})
        using(var img=Image.FromFile(file)){
            var pane=new Panel{Dock=DockStyle.Fill,AutoScroll=true};
            var pic=new PictureBox{Image=img,Dock=DockStyle.Fill,SizeMode=PictureBoxSizeMode.Zoom,Cursor=Cursors.Hand};
            pic.Click+=(s,e)=>{if(pic.Dock==DockStyle.Fill){pic.Dock=DockStyle.None;pic.Size=new Size(Math.Max(img.Width,pane.Width*2),Math.Max(img.Height,pane.Height*2));}else{pane.AutoScrollPosition=Point.Empty;pic.Dock=DockStyle.Fill;}};
            pane.Controls.Add(pic);viewer.Controls.Add(pane);
            viewer.KeyDown+=(s,e)=>{if(e.KeyCode==Keys.Escape)viewer.Close();};viewer.ShowDialog(this);
        }
    }
    void Intro(int i){
        Page("Student introduction   /   "+(i+1)+" of 7");
        if(i<6){
            string file=introPath(i);
            var pic=new PictureBox{Image=Image.FromFile(file),Bounds=new Rectangle(13,69,570,443),SizeMode=PictureBoxSizeMode.Zoom,Cursor=Cursors.Hand};
            pic.Click+=(s,e)=>Try(()=>ZoomArt(file));area.Controls.Add(pic);
        }else{
            string[] taps={"Start coach","Review the run","Clear feedback"};
            string[] what={"The coach watches your next attempt.","Recording ends. Your review stays visible.","Return to free driving. Tap again to start."};
            for(int j=0;j<3;j++){
                int y=97+132*j;L("0"+(1+j),25,y,89,80,51,phaseColors[j]).Font=face(51,FontStyle.Bold|FontStyle.Italic);
                L(taps[j],120,y,445,45,30,phaseColors[j]);L(what[j],120,y+48,438,72,20,Color.White);
            }
        }
        int x=608,w=393;bool detail=i==0 && part>=0;
        L(detail?parts[part]:titles[i],x,93,w,65,36,detail?phaseColors[part]:Color.White).Font=face(36,FontStyle.Bold|FontStyle.Italic);
        L(detail?lessons[part]:tips[i],x,167,w,179,21,Color.White);
        L(i==0?"EXPLORE ALL FOUR PARTS":i==5?"EARNING A STICKER":i==6?"READ YOUR REVIEW":i==4?"SIMULATOR DRILL":"WITH YOUR INSTRUCTOR",x,354,w,28,16,Color.Gold);
        L(i==0?System.Linq.Enumerable.Range(0,4).Count(n=>(visited&(1<<n))!=0)+" of 4 viewed. Click the diagram to enlarge it.":coach[i],x,392,w,137,18,Color.White);
        if(i==0){
            for(int j=0;j<4;j++){
                int n=j;var tab=B(((visited&(1<<n))!=0?"✓   ":"")+parts[n],19+n*247,533,244,()=>ChoosePart(n),49);
                tab.BackColor=phaseColors[n];tab.ForeColor=Color.Black;tab.Font=face(19,FontStyle.Bold);
                if(part==n){activeTab=tab;tab.FlatAppearance.BorderSize=4;tab.FlatAppearance.BorderColor=Color.White;pulse.Start();}
            }
        }else if(i<6)L("Click the diagram to enlarge it.",24,535,540,34,17,Color.Silver);
        if(i>0)B("Previous",20,601,150,()=>Intro(i-1));
        B("Handbook",184,601,160,()=>Read(i==0&&part>=0?pages[part]:i<3?refs[i]:i==3?7:i==4?14:17,i));
        var next=B(i==6?"Start school":"Next",757,601,244,()=>{if(!CanAdvance(i))return;if(i==6)Play();else Intro(i+1);});
        next.ForeColor=mint;next.Enabled=CanAdvance(i);
        if(!next.Enabled){next.Text="View all four to continue";next.BackColor=Color.LightGray;}
        FinishPage();
    }
    string[] chapters={"Cover","Contents","Timeline","Noticing Drifting","You Can Do It Too","Buying a Drift Car","Four parts","Approach","Initiation","Clutch Kick","Hand Brake","Advanced Skills","Control","Exit and transitions","Donuts","Figure 8s","Skills Tree 1","Skills Tree 2","Troubleshooting","Troubleshooting 2","Prep for Track","Where and When","Back cover"};
    void Read(int n,int from){
        Page("Handbook   /   "+n+" of 23");
        if(from>=0)B("Return to intro",605,12,180,()=>Intro(from));
        if(File.Exists(spread(n))){
            var panel=new Panel{Bounds=new Rectangle(10,66,1000,536),AutoScroll=true};
            var pic=new PictureBox{Image=Image.FromFile(spread(n)),Size=new Size(975,530),SizeMode=PictureBoxSizeMode.Zoom,Cursor=Cursors.Hand};
            bool large=false;
            fitImage=()=>{pic.Size=large?new Size(Math.Max(1800,panel.Width*2),Math.Max(1392,panel.Height*2)):new Size(panel.ClientSize.Width,panel.ClientSize.Height);};
            pic.Click+=(s,e)=>{large=!large;panel.AutoScrollPosition=Point.Empty;fitImage();};
            panel.Controls.Add(pic);area.Controls.Add(panel);panel.Disposed+=(s,e)=>pic.Image.Dispose();
            B("Previous",21,612,140,()=>Read(Math.Max(1,n-1),from));
            var list=new ComboBox{Bounds=new Rectangle(178,618,337,30),DropDownStyle=ComboBoxStyle.DropDownList,Font=face(17)};
            list.Items.AddRange(chapters);list.SelectedIndex=n-1;list.SelectionChangeCommitted+=(s,e)=>Read(list.SelectedIndex+1,from);area.Controls.Add(list);
            L("Click page to zoom",550,621,220,33,16,Color.Silver);
            B("Next",843,612,145,()=>Read(Math.Min(23,n+1),from));
        }else{
            L("Learning to Drift",70,110,820,70,48,Color.White);
            L("Choose your local handbook PDF once to open it offline. Your copy stays on this computer.",70,195,810,90,22,Color.White);
            B("Choose PDF",70,321,240,()=>{using(var d=new OpenFileDialog{Filter="PDF files|*.pdf"})if(d.ShowDialog()==DialogResult.OK && Path.GetExtension(d.FileName).ToLowerInvariant()==".pdf"){Write("school-book.txt",d.FileName);Read(n,from);}});
            if(File.Exists(config("school-book.txt"))){
                var file=File.ReadAllText(config("school-book.txt"));
                if(File.Exists(file)&&Path.GetExtension(file).ToLowerInvariant()==".pdf"&&Path.IsPathRooted(file)&&!file.StartsWith(@"\\"))
                    B("Open handbook",330,321,240,()=>Process.Start(new ProcessStartInfo(file){UseShellExecute=true}));
            }
            B("Read lesson guide",70,390,240,StartIntro);
        }
        FinishPage();
    }

    static XDocument LoadDoc(string f){
        string p=config(f);if(!File.Exists(p))p=Path.Combine(data,"config",f);
        if(!File.Exists(p)&&f=="school-controls.xml")return new XDocument(new XElement("params",new XAttribute("name","Drift School controls")));
        using(var reader=XmlReader.Create(p,new XmlReaderSettings{XmlResolver=null,DtdProcessing=DtdProcessing.Parse,MaxCharactersFromEntities=10000}))
            return XDocument.Load(reader);
    }
    static void SaveDoc(string f,XDocument doc){
        if(Process.GetProcessesByName("speed-dreams-2").Length!=0)throw new IOException("Close the game before saving settings.");
        Directory.CreateDirectory(cfg);string file=config(f),tmp=file+"."+Guid.NewGuid()+".tmp";
        if(doc.DocumentType!=null)doc.DocumentType.ReplaceWith(new XDocumentType("params",null,"params.dtd",null));
        using(var w=XmlWriter.Create(tmp,new XmlWriterSettings{Indent=true,Encoding=new System.Text.UTF8Encoding(false)}))doc.Save(w);
        if(File.Exists(file))File.Replace(tmp,file,file+".v36-backup");else File.Move(tmp,file);
    }
    static XElement Child(XElement parent,string kind,string name){
        var e=parent.Elements(kind).FirstOrDefault(t=>(string)t.Attribute("name")==name);
        if(e==null){e=new XElement(kind,new XAttribute("name",name));parent.Add(e);}return e;
    }
    static XElement Section(XDocument doc,string path){
        var e=doc.Root;foreach(var part in path.Split('/'))e=Child(e,"section",part);return e;
    }
    static void Set(XDocument d,string path,string key,object val){
        Child(Section(d,path),val is string?"attstr":"attnum",key).SetAttributeValue("val",val);
    }
    static string Get(XDocument d,string path,string key,string fallback){
        var e=Section(d,path).Elements().FirstOrDefault(x=>(string)x.Attribute("name")==key);
        return e==null?fallback:(string)e.Attribute("val")??fallback;
    }
    void Options(bool audio){
        Page(audio?"Audio":"Graphics");
        var files=new Dictionary<string,XDocument>();
        var tabs=new TabControl{Bounds=new Rectangle(20,83,980,485),Font=face(16)};
        area.Controls.Add(tabs);
        var changed=new HashSet<string>();
        foreach(string f in audio?new[]{"sound.xml"}:new[]{"screen.xml","graph.xml"}){
            var doc=LoadDoc(f);files[f]=doc;
            foreach(var section in doc.Root.Elements("section")){
                string name=(string)section.Attribute("name");
                if(!audio && !new[]{"Validated Screen Properties","OpenGL Selected Features","Window Properties","Graphic"}.Contains(name))continue;
                var tab=new TabPage(name.Replace("Validated Screen Properties","Display").Replace("OpenGL Selected Features","Rendering").Replace("Graphic","Scene & effects")){BackColor=ink,AutoScroll=true};
                tabs.TabPages.Add(tab);int i=0;
                foreach(var entry in section.Elements().Where(x=>x.Attribute("val")!=null)){
                    string key=(string)entry.Attribute("name"),val=(string)entry.Attribute("val");if(key=="default music")continue;
                    int x=20+470*(i%2),y=18+49*(i/2);i++;
                    tab.Controls.Add(new Label{Bounds=new Rectangle(x,y+4,245,30),ForeColor=Color.White,Text=key+((string)entry.Attribute("unit")=="%"?" (%)":"")});
                    if(entry.Name=="attnum"){
                        decimal v;if(!Decimal.TryParse(val,NumberStyles.Float,CultureInfo.InvariantCulture,out v))continue;
                        decimal low=key=="window width"?800:key=="window height"?600:key=="gamma"||key.EndsWith("interval")||key=="screen distance"||key=="arc ratio"?.01m:0;
                        decimal high=audio?100:key.StartsWith("window ")?8192:key=="gamma"?4:key=="startup display"?Screen.AllScreens.Length-1:key=="multi-sampling samples"?16:key=="max texture size"?16384:key=="anisotropic filtering"?16:key=="smoke value"||key=="skid value"?5000:100000;
                        var field=new NumericUpDown{Bounds=new Rectangle(x+245,y,180,30),Minimum=Math.Min(low,v),Maximum=Math.Max(high,v),DecimalPlaces=key=="gamma"||key.Contains("interval")||key=="LOD Factor"||key=="screen distance"||key=="arc ratio"||v!=Math.Truncate(v)?3:0,Value=v};
                        if(field.DecimalPlaces>0)field.Increment=.05m;
                        field.ValueChanged+=(s,e)=>{entry.SetAttributeValue("val",field.Value.ToString("0.###",CultureInfo.InvariantCulture));changed.Add(f);};
                        tab.Controls.Add(field);
                    }else{
                        string choices=(string)entry.Attribute("in")??(key=="state"?"openal,disabled":key=="scene lod"||key=="texture environment"?"full,low":key=="shadow quality"?"little,medium,full":key=="shadow type"?"none,light shadowmap,shadowmap":key=="shaders"?"none,normal":key=="monitor type"?"none,16:9,4:3":val=="yes"||val=="no"?"yes,no":val=="true"||val=="false"?"true,false":"enabled,disabled");
                        var field=new ComboBox{Bounds=new Rectangle(x+245,y,180,35),DropDownStyle=ComboBoxStyle.DropDownList};
                        field.Items.AddRange((val+","+choices).Split(',').Distinct().ToArray());field.SelectedIndex=0;
                        field.SelectionChangeCommitted+=(s,e)=>{entry.SetAttributeValue("val",field.SelectedItem);changed.Add(f);};
                        tab.Controls.Add(field);
                    }
                }
            }
        }
        L("Changes apply next launch. Display support depends on your graphics driver.",24,594,700,60,16,Color.Silver);
        B("Save and return",755,590,238,()=>{foreach(var f in changed)SaveDoc(f,files[f]);Home();}).ForeColor=mint;
        FinishPage();
    }
    [StructLayout(LayoutKind.Sequential)]struct Id{public long a,b;}
    const string dll="SDL2.dll";
    [DllImport(dll)]static extern int SDL_Init(uint flags);
    [DllImport(dll)]static extern void SDL_Quit();
    [DllImport(dll)]static extern int SDL_NumJoysticks();
    [DllImport(dll)]static extern IntPtr SDL_JoystickOpen(int i);
    [DllImport(dll)]static extern void SDL_JoystickClose(IntPtr j);
    [DllImport(dll)]static extern void SDL_JoystickUpdate();
    [DllImport(dll)]static extern int SDL_JoystickNumAxes(IntPtr j);
    [DllImport(dll)]static extern int SDL_JoystickNumButtons(IntPtr j);
    [DllImport(dll)]static extern short SDL_JoystickGetAxis(IntPtr j,int a);
    [DllImport(dll)]static extern byte SDL_JoystickGetButton(IntPtr j,int b);
    [DllImport(dll)]static extern IntPtr SDL_JoystickName(IntPtr j);
    [DllImport(dll)]static extern Id SDL_JoystickGetGUID(IntPtr j);
    [DllImport(dll)]static extern void SDL_JoystickGetGUIDString(Id id,System.Text.StringBuilder b,int len);
    [DllImport(dll)]static extern IntPtr SDL_GetScancodeName(int code);
    [DllImport("kernel32",CharSet=CharSet.Unicode)]static extern bool SetDllDirectory(string path);
    [DllImport("user32")]static extern uint MapVirtualKey(uint code,uint mode);
    [DllImport("user32")]static extern short GetAsyncKeyState(int key);
    Timer timer=new Timer{Interval=33};
    List<IntPtr> pads=new List<IntPtr>();
    int waiting=-1;bool active;
    void StopDevices(){
        waiting=-1;timer.Stop();timer.Dispose();timer=new Timer{Interval=33};
        foreach(var j in pads)SDL_JoystickClose(j);pads.Clear();
        if(active)SDL_Quit();active=false;
    }
    string[] drives={"Steer left","Steer right","Throttle","Brake","Handbrake","Shift up","Shift down","Clutch","Reset camera","Horn","Coach","Event marker","Pause","Reset car","Save start","Look back"};
    int[] defaults={80,79,82,81,44,27,29,225,25,11,69,73,41,42,74,0};
    int[] actions={-1,-1,-1,-1,6,7,8,9,-1,0,1,2,3,4,5,10};
    int[] standard={7,10,11,6,12,4,0,1,2,9,3};
    string[] logical={"A","B","X","Y","Back","Guide","Start","L3","R3","LB","RB","D-pad up","D-pad down","D-pad left","D-pad right"};
    int Scan(int vk){
        if(vk>=65&&vk<=90)return vk-61;
        if(vk>=112&&vk<=123)return vk-54;
        if(vk>=49&&vk<=57)return vk-19;
        int[] keys={48,13,27,8,9,32,45,36,33,46,35,34,39,37,40,38,162,160,164,163,161,165};
        int[] codes={39,40,41,42,43,44,73,74,75,76,77,78,79,80,81,82,224,225,226,228,229,230};
        int i=Array.IndexOf(keys,vk);return i<0?0:codes[i];
    }
    void ControlsPage(){
        Page("Controls");
        var d=LoadDoc("school-controls.xml");
        SetDllDirectory(bin);
        Environment.SetEnvironmentVariable("SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS","1");
        active=SDL_Init(0x2200)==0;
        var devices=new ComboBox{Bounds=new Rectangle(25,75,445,34),Font=face(17),DropDownStyle=ComboBoxStyle.DropDownList};
        devices.Items.Add("Keyboard");
        if(active)for(int i=0;i<SDL_NumJoysticks();i++){
            IntPtr j=SDL_JoystickOpen(i);if(j==IntPtr.Zero)continue;
            pads.Add(j);devices.Items.Add(Marshal.PtrToStringAnsi(SDL_JoystickName(j))??"Controller / wheel");
        }
        devices.SelectedIndex=0;area.Controls.Add(devices);
        B("Scan devices",485,71,168,ControlsPage);
        var info=L("Select a binding. Hold a key, press a button or move an axis fully and return it.",25,126,970,49,17,sky);
        var live=L("",25,571,956,46,16,mint);
        int[] mapped=new int[drives.Length];Button[] rows=new Button[drives.Length];
        for(int i=0;i<drives.Length;i++){
            int n=i,x=23+(i/8)*496,y=174+i%8*48;
            mapped[i]=int.Parse(i<9?Get(d,"driving keys",drives[i],defaults[i].ToString()):Get(d,"actions/"+actions[i],"key",defaults[i].ToString()));
            L(drives[i],x,y+8,152,32,17,Color.White);
            rows[i]=B("",x+150,y,318,()=>{waiting=waiting==n?-1:n;});
        }
        int[] rest=null;int axis=-1,peak=0,previous=-1;
        string guid="";
        devices.SelectedIndexChanged+=(s,e)=>{waiting=-1;rest=null;previous=-1;};
        timer.Tick+=(s,e)=>{
            if(Form.ActiveForm!=this)return;
            int di=devices.SelectedIndex-1;
            IntPtr pad=di<0?IntPtr.Zero:pads[di];
            int button=-1,code=0;
            int[] values=new int[0];
            if(di<0){
                for(int vk=8;vk<=165;vk++)if((GetAsyncKeyState(vk)&0x8000)!=0&&Scan(vk)>0){code=Scan(vk);break;}
                live.Text=code==0?"Press a key to test its mapping.":"Key down   /   "+Marshal.PtrToStringAnsi(SDL_GetScancodeName(code));
            }else{
                SDL_JoystickUpdate();
                for(int b=0;b<SDL_JoystickNumButtons(pad);b++)if(SDL_JoystickGetButton(pad,b)!=0){button=b;break;}
                values=Enumerable.Range(0,Math.Max(0,SDL_JoystickNumAxes(pad))).Select(i=>(int)SDL_JoystickGetAxis(pad,i)).ToArray();
                if(rest==null){
                    var sb=new System.Text.StringBuilder(33);SDL_JoystickGetGUIDString(SDL_JoystickGetGUID(pad),sb,33);guid=sb.ToString();
                }
                live.Text=(button>=0?"Button "+button+"    ":"")+String.Join("    ",values.Take(8).Select((v,i)=>"Axis "+i+"   "+Math.Round(v/327.68)+"%"));
            }
            if(rest==null||waiting!=previous){rest=values;axis=-1;peak=0;previous=waiting;}
            if(waiting>=0){
                int n=waiting;string p="actions/"+actions[n];
                if(di<0 && code>0){
                    if(code!=mapped[n]&&mapped.Contains(code))info.Text="Already used by "+drives[Array.IndexOf(mapped,code)]+". Choose a different key.";
                    else{
                        mapped[n]=code;
                        if(n<9){Set(d,"driving keys",drives[n],code);Set(d,"driving keys","custom",1);}
                        else Set(d,p,"key",code);
                        info.Text=drives[n]+" mapped. Save to apply.";
                    }
                    waiting=-1;
                }else if(di>=0&&n<4&&rest!=null&&rest.Length==values.Length){
                    for(int i=0;i<values.Length;i++)if(Math.Abs(values[i]-rest[i])>Math.Max(6500,Math.Abs(peak))){axis=i;peak=values[i]-rest[i];}
                    if(axis>=0 && Math.Abs(values[axis]-rest[axis])<2300){
                        p="axes/"+drives[n];Set(d,p,"device",guid);Set(d,p,"axis",axis);Set(d,p,"rest",rest[axis]);Set(d,p,"end",rest[axis]+peak);
                        info.Text=drives[n]+" calibrated. Save to apply.";waiting=-1;
                    }
                }else if(di>=0&&button>=0&&actions[n]>=0){
                    Set(d,p,"button",button);Set(d,p,"raw",1);waiting=-1;info.Text=drives[n]+" mapped. Raw button numbers apply across devices.";
                }
            }
            for(int i=0;i<drives.Length;i++){
                string p="actions/"+actions[i],caption="";bool hit=false;
                if(di<0){
                    caption=mapped[i]==0?"Unbound":Marshal.PtrToStringAnsi(SDL_GetScancodeName(mapped[i]));hit=code!=0&&mapped[i]==code;
                }else if(i<4){
                    p="axes/"+drives[i];int a=int.Parse(Get(d,p,"axis","-1"));
                    caption=a<0?"Default axis":Get(d,p,"device","")!=guid?"Other device":"Axis "+a;
                    if(a>=0&&a<values.Length&&Get(d,p,"device","")==guid){
                        int r=int.Parse(Get(d,p,"rest","0")),end=int.Parse(Get(d,p,"end","0"));
                        if(end!=r){int val=Math.Max(0,Math.Min(100,(values[a]-r)*100/(end-r)));caption+="    "+val+"%";hit=val>8;}
                    }
                }else if(i==8)caption="R3  /  fixed";
                else{
                    int b=int.Parse(Get(d,p,"button",standard[actions[i]].ToString()));
                    bool raw=Get(d,p,"raw","0")=="1";caption=raw?"Button "+b:b>=0&&b<logical.Length?logical[b]:"Unbound";hit=raw&&button>=0&&button==b;
                }
                rows[i].Enabled=di<0||i!=8;
                rows[i].Text=waiting==i?(di<0?"Press a key":i<4?"Move fully, then return":"Press a button"):caption;
                rows[i].ForeColor=hit?mint:waiting==i?sky:Color.White;
            }
        };
        timer.Start();
        B("Save and return",756,617,236,()=>{SaveDoc("school-controls.xml",d);Home();}).ForeColor=mint;
        L("Keyboard and wheel / controller bindings can be used together.",25,626,700,36,16,Color.Silver);
        FinishPage();
    }

    School(){
        AutoScaleMode=AutoScaleMode.None;
        Text="SpeedHero  /  Drift School V37";ClientSize=new Size(1020,670);StartPosition=FormStartPosition.CenterScreen;
        BackColor=Color.Black;ForeColor=Color.White;AutoScroll=false;MinimumSize=new Size(780,540);KeyPreview=true;
        KeyDown+=(s,e)=>{if(e.KeyCode==Keys.F11){e.Handled=true;ToggleFull();}};
        pulse.Tick+=(s,e)=>{if(activeTab!=null&&!activeTab.IsDisposed){
            int v=150+(int)(105*Math.Sin(Environment.TickCount*.006));activeTab.FlatAppearance.BorderColor=Color.FromArgb(v,v,v);
        }};
        area.Size=new Size(1020,670);Controls.Add(area);area.Paint+=Grid;
        if(!File.Exists(spread(1)))book=Path.Combine(cfg,"Handbook");
        if(File.Exists(spread(1)))cover=Image.FromFile(spread(1));
        FormClosed+=(s,e)=>{StopDevices();if(cover!=null)cover.Dispose();pulse.Dispose();};Home();ClientSizeChanged+=(s,e)=>Fit();WindowState=FormWindowState.Maximized;
    }
    [STAThread]static int Main(string[] args){
        try{
            Application.EnableVisualStyles();Application.SetCompatibleTextRenderingDefault(false);
            if(args.Length==2&&args[0]=="--art"){
                Art.Generate(root,args[1]);return 0;
            }
            if(args.Length==1&&args[0]=="--self-test"){
                cfg=Path.Combine(Path.GetTempPath(),"speedhero-"+Guid.NewGuid());
                using(var form=new School()){
                    foreach(string file in new[]{"screen.xml","graph.xml","sound.xml"}){
                        var options=LoadDoc(file);SaveDoc(file,options);
                        if(LoadDoc(file).Root.Name!="params")throw new InvalidDataException(file);
                    }
                    form.Options(false);form.Options(true);form.ControlsPage();
                    form.StartIntro();
                    if(form.CanAdvance(0))return 3;
                    foreach(int n in new[]{1,1,0,2})form.ChoosePart(n);
                    if(form.CanAdvance(0))return 4;
                    form.ChoosePart(3);if(!form.CanAdvance(0))return 5;
                    for(int i=0;i<7;i++)form.Intro(i);
                    for(int i=1;i<=23;i++){
                        if(!File.Exists(form.spread(i)))throw new FileNotFoundException(form.spread(i));
                        form.Read(i,-1);
                    }
                    form.Home();
                    var d=LoadDoc("school-controls.xml");Set(d,"driving keys","Throttle",82);SaveDoc("school-controls.xml",d);
                    if(Get(LoadDoc("school-controls.xml"),"driving keys","Throttle","")!="82")return 2;
                }
                return 0;
            }
            Application.Run(new School());return 0;
        }catch(Exception e){
            if(args.Length>0)File.WriteAllText(Path.Combine(root,"launcher-error.txt"),e.ToString());else MessageBox.Show(e.Message);
            return 1;
        }
    }
}
