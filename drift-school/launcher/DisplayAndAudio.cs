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
        var sizes=new[]{80,100,120};
        var scale=new ComboBox{Bounds=new Rectangle(24,68,310,36),DropDownStyle=ComboBoxStyle.DropDownList};
        if(!audio){
            var hud=new TabPage("Input HUD"){BackColor=ink};
            tabs.TabPages.Add(hud);
            hud.Controls.Add(new Label{Text="Pedals, steering and handbrake",ForeColor=Color.White,Bounds=new Rectangle(24,22,650,35)});
            scale.Items.AddRange(new object[]{"Small (80%)","Medium (100%)","Large (120%)"});
            int saved;
            string path=config("input-hud-scale.txt");
            if(!File.Exists(path)||!int.TryParse(File.ReadAllText(path),out saved)||!sizes.Contains(saved))saved=100;
            scale.SelectedIndex=Array.IndexOf(sizes,saved);
            hud.Controls.Add(scale);
            hud.Controls.Add(new Label{Text="Applies to driving and instructor rides. Show or hide your driving inputs on the launcher home screen.",ForeColor=Color.Silver,Bounds=new Rectangle(24,125,740,85)});
        }else scale.Dispose();
        B("Save and return",755,590,238,()=>{
            if(!audio)Write("input-hud-scale.txt",sizes[scale.SelectedIndex].ToString());
            foreach(var f in changed)SaveDoc(f,files[f]);ReturnToMenu();}).ForeColor=mint;
        FinishPage();
    }
}
