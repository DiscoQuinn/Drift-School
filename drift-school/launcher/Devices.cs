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

partial class School {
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
    [DllImport(dll)]static extern IntPtr SDL_GameControllerOpen(int i);
    [DllImport(dll)]static extern void SDL_GameControllerClose(IntPtr pad);
    [DllImport(dll)]static extern byte SDL_GameControllerGetButton(IntPtr pad,int id);
    [DllImport(dll)]static extern short SDL_GameControllerGetAxis(IntPtr pad,int id);
    [DllImport(dll)]static extern IntPtr SDL_JoystickNameForIndex(int i);
    readonly List<IntPtr> controllers=new List<IntPtr>();

    string DeviceSummary() {
        SetDllDirectory(bin);
        if(SDL_Init(0x2200)!=0) return "Keyboard   /   Controller scan unavailable";
        try {
            int count=SDL_NumJoysticks();
            if(count<=0) return "Keyboard   /   Plug in a pad or wheel and open Controls to scan again.";
            return "Keyboard   +   "+Marshal.PtrToStringAnsi(SDL_JoystickNameForIndex(0))+
                (count>1?"   +   "+(count-1)+" more":"");
        } finally { SDL_Quit(); }
    }

    void StopDevices(){
        waiting=-1;timer.Stop();timer.Dispose();timer=new Timer{Interval=33};
        foreach(var c in controllers)if(c!=IntPtr.Zero)SDL_GameControllerClose(c);
        controllers.Clear();
        foreach(var j in pads)SDL_JoystickClose(j);pads.Clear();
        if(active)SDL_Quit();active=false;
    }
    string[] drives={"Steer left","Steer right","Throttle","Brake","Handbrake","Shift up","Shift down","Clutch","Reset camera","Horn","Coach","Event marker","Pause","Reset car","Save start","Look back"};
    int[] defaults={80,79,82,81,44,27,29,225,25,11,69,73,41,42,74,0};
    int[] actions={-1,-1,-1,-1,6,7,8,9,-1,0,1,2,3,4,5,10};
    int[] standard={7,10,11,6,12,4,0,1,2,9,3};
    string[] logical={"A / Cross","B / Circle","X / Square","Y / Triangle","Back","Guide","Start","L3","R3","LB / L1","RB / R1","D-pad up","D-pad down","D-pad left","D-pad right"};
    int Scan(int vk){
        if(vk>=65&&vk<=90)return vk-61;
        if(vk>=112&&vk<=123)return vk-54;
        if(vk>=49&&vk<=57)return vk-19;
        int[] keys={48,13,27,8,9,32,45,36,33,46,35,34,39,37,40,38,162,160,164,163,161,165};
        int[] codes={39,40,41,42,43,44,73,74,75,76,77,78,79,80,81,82,224,225,226,228,229,230};
        int i=Array.IndexOf(keys,vk);return i<0?0:codes[i];
    }
    // SDL logical buttons follow the mapped controller layout. A raw number may
    // mean a different action on another device. Show every held input during
    // testing, but accept only one unambiguous button when capturing a binding.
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
            controllers.Add(SDL_GameControllerOpen(i));
            pads.Add(j);devices.Items.Add(Marshal.PtrToStringAnsi(SDL_JoystickName(j))??"Controller / wheel");
        }
        devices.SelectedIndex=pads.Count>0?1:0;area.Controls.Add(devices);
        B("Scan devices",485,71,168,ControlsPage);
        var info=L("Select a binding. Hold a key, press a button or move an axis fully and return it.",25,126,970,49,17,sky);
        var live=L("",25,565,956,44,16,mint);
        int[] mapped=new int[drives.Length];Button[] rows=new Button[drives.Length];
        for(int i=0;i<drives.Length;i++){
            int n=i,x=23+(i/8)*496,y=181+i%8*48;
            mapped[i]=int.Parse(i<9?Get(d,"driving keys",drives[i],defaults[i].ToString()):Get(d,"actions/"+actions[i],"key",defaults[i].ToString()));
            L(drives[i],x,y+8,144,32,17,Color.White);
            rows[i]=B("",x+150,y,318,()=>{waiting=waiting==n?-1:n;});
        }
        int[] rest=null;int axis=-1,peak=0,previous=-1;
        string guid="";
        devices.SelectedIndexChanged+=(s,e)=>{waiting=-1;rest=null;previous=-1;};
        timer.Tick+=(s,e)=>{
            if(Form.ActiveForm!=this)return;
            int di=devices.SelectedIndex-1;
            IntPtr pad=di<0?IntPtr.Zero:pads[di];
            IntPtr controller=di<0?IntPtr.Zero:controllers[di];
            var held=new HashSet<int>();
            var logicalHeld=new HashSet<int>();
            int button=-1,code=0;
            int[] values=new int[0];
            if(di<0){
                for(int vk=8;vk<=165;vk++)if((GetAsyncKeyState(vk)&0x8000)!=0&&Scan(vk)>0){held.Add(Scan(vk));if(code==0)code=Scan(vk);}
                live.Text=code==0?"Press a key to test its mapping.":"Key down   /   "+Marshal.PtrToStringAnsi(SDL_GetScancodeName(code));
            }else{
                SDL_JoystickUpdate();
                for(int b=0;b<SDL_JoystickNumButtons(pad);b++)if(SDL_JoystickGetButton(pad,b)!=0)held.Add(b);
                if(held.Count==1)button=held.First();
                if(controller!=IntPtr.Zero)for(int b=0;b<logical.Length;b++)
                    if(SDL_GameControllerGetButton(controller,b)!=0)logicalHeld.Add(b);
                values=Enumerable.Range(0,Math.Max(0,SDL_JoystickNumAxes(pad))).Select(i=>(int)SDL_JoystickGetAxis(pad,i)).ToArray();
                if(rest==null){
                    var sb=new System.Text.StringBuilder(33);SDL_JoystickGetGUIDString(SDL_JoystickGetGUID(pad),sb,33);guid=sb.ToString();
                }
                live.Text=(held.Count>0?"Buttons "+String.Join("+",held)+"    ":"")+String.Join("    ",values.Take(8).Select((v,i)=>"Axis "+i+"   "+Math.Round(v/327.68)+"%"));
            }
            if(rest==null||waiting!=previous){rest=values;axis=-1;peak=0;previous=waiting;}
            if(waiting>=0){
                int n=waiting;string p="actions/"+actions[n];
                if(di<0 && held.Count==1 && code>0){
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
                    bool portable=logicalHeld.Count==1;
                    int selected=portable?logicalHeld.First():button;
                    bool conflict=portable && selected==8;
                    for(int k=0;k<standard.Length;k++) {
                        if(k==actions[n])continue;
                        string key="actions/"+k;
                        bool raw=Get(d,key,"raw","0")=="1";
                        if(raw!=portable && Get(d,key,"button",standard[k].ToString())==selected.ToString())conflict=true;
                    }
                    if(conflict) info.Text="Already assigned. Choose another button.";
                    else {
                        Set(d,p,"button",selected);Set(d,p,"raw",portable?0:1);
                        info.Text=drives[n]+(portable?" mapped across supported pads.":" mapped using shared raw button numbers.");
                    }
                    waiting=-1;
                }
            }
            for(int i=0;i<drives.Length;i++){
                string p="actions/"+actions[i],caption="";bool hit=false;
                if(di<0){
                    caption=mapped[i]==0?"Unbound":Marshal.PtrToStringAnsi(SDL_GetScancodeName(mapped[i]));hit=held.Contains(mapped[i]);
                }else if(i<4){
                    p="axes/"+drives[i];int a=int.Parse(Get(d,p,"axis","-1"));
                    caption=a<0?"Default axis":Get(d,p,"device","")!=guid?"Other device":"Axis "+a;
                    if(a<0 && controller!=IntPtr.Zero) {
                        int value=SDL_GameControllerGetAxis(controller,i<2?0:i==2?5:4);
                        int pct=Math.Min(100,Math.Max(0,(i==0?-value:value)*100/32767));
                        caption=(i<2?"Left stick":i==2?"RT / R2":"LT / L2")+"    "+pct+"%";
                        hit=pct>8;
                    }
                    if(a>=0&&a<values.Length&&Get(d,p,"device","")==guid){
                        int r=int.Parse(Get(d,p,"rest","0")),end=int.Parse(Get(d,p,"end","0"));
                        if(end!=r){int val=Math.Max(0,Math.Min(100,(values[a]-r)*100/(end-r)));caption+="    "+val+"%";hit=val>8;}
                    }
                }else if(i==8){caption="R3  /  fixed";hit=logicalHeld.Contains(8);}
                else{
                    int b=int.Parse(Get(d,p,"button",standard[actions[i]].ToString()));
                    bool raw=Get(d,p,"raw","0")=="1";caption=raw?"Button "+b:b>=0&&b<logical.Length?logical[b]:"Unbound";hit=raw?held.Contains(b):logicalHeld.Contains(b);
                }
                rows[i].Enabled=di<0||i!=8;
                rows[i].Text=waiting==i?(di<0?"Press a key":i<4?"Move fully, then return":"Press a button"):caption;
                rows[i].ForeColor=hit?mint:waiting==i?sky:Color.White;
            }
        };
        timer.Start();
        B("Save and return",756,617,236,()=>{SaveDoc("school-controls.xml",d);ReturnToMenu();}).ForeColor=mint;
        L("Keyboard and pad work together. For an analog clutch use in-game calibration.",25,626,700,36,16,Color.Silver);
        FinishPage();
    }

}
