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
    [STAThread]static int Main(string[] args){
        try{
            Application.EnableVisualStyles();Application.SetCompatibleTextRenderingDefault(false);
            if(args.Length==2&&args[0]=="--art"){
                Art.Generate(root,args[1]);
                foreach(string plate in new[]{"school-options","school-secondary","school-pause","school-stations"}){
                    using(var image=Image.FromFile(Path.Combine(args[1],plate+".png"))){
                        if(image.Width!=1280 || image.Height!=960)throw new InvalidDataException(plate);
                    }
                }
                return 0;
            }
            if(args.Length==1&&args[0]=="--self-test"){
                cfg=Path.Combine(Path.GetTempPath(),"speedhero-"+Guid.NewGuid());
                using(var form=new School()){
                    if(!form.firstDrive || Directory.Exists(cfg))return 6;
                    form.ControlsPage();
                    form.ReturnToMenu();
                    form.CompleteSetup();
                    RecordingHistory.Check(Path.Combine(cfg,"samples"));
                    if(NewPlayer() || !File.Exists(config("school-controls.xml")))return 7;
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
            if(Process.GetProcessesByName("speed-dreams-2").Length==0)
                RecordingHistory.Maintain(Path.Combine(cfg,"..","telemetry"));
            Application.Run(new School());return 0;
        }catch(Exception e){
            if(args.Length>0)File.WriteAllText(Path.Combine(root,"launcher-error.txt"),e.ToString());else MessageBox.Show(e.Message);
            return 1;
        }
    }
}
