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
    Color[] phaseColors={Art.Phase(0),Art.Phase(1),Art.Phase(2),Art.Phase(3)};
    int[] refs={7,15,16,0,0,0,0};
    string spread(int n){return Path.Combine(book,"book-"+n.ToString("00")+".jpg");}
    string introPath(int step){
        if(step==0&&part>=0)return spread(pages[part]);
        return step<3?spread(refs[step]):Path.Combine(book,new[]{"corner.png","manji.png","skills.png"}[step-3]);
    }
    void ZoomArt(string file){
        using(var viewer=new Form{Text="Click the image or press Esc to return",BackColor=Color.Black,KeyPreview=true,WindowState=FormWindowState.Maximized})
        using(var img=Image.FromFile(file)){
            var pane=new Panel{Dock=DockStyle.Fill,AutoScroll=true};
            var pic=new PictureBox{Image=img,Dock=DockStyle.Fill,SizeMode=PictureBoxSizeMode.Zoom,Cursor=Cursors.Hand};
            pic.Click+=(s,e)=>viewer.Close();
            var toggle=new Button{Text="Zoom   /   Fit      -      Click the image to return",Dock=DockStyle.Top,Height=42,ForeColor=Color.White,BackColor=Color.FromArgb(31,34,40),FlatStyle=FlatStyle.Flat};
            viewer.Controls.Add(toggle);
            toggle.Click+=(s,e)=>{if(pic.Dock==DockStyle.Fill){pic.Dock=DockStyle.None;pic.Size=new Size(Math.Max(img.Width,pane.Width*2),Math.Max(img.Height,pane.Height*2));}else{pane.AutoScrollPosition=Point.Empty;pic.Dock=DockStyle.Fill;}};
            pane.Controls.Add(pic);viewer.Controls.Add(pane);pane.BringToFront();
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
                tab.FlatAppearance.MouseOverBackColor=phaseColors[n];tab.BackColor=phaseColors[n];tab.ForeColor=Color.Black;tab.Font=face(19,FontStyle.Bold);
                if(part==n){activeTab=tab;tab.FlatAppearance.BorderSize=4;tab.FlatAppearance.BorderColor=Color.White;pulse.Start();}
            }
        }else if(i<6)L("Click the diagram to enlarge it.",24,535,540,34,17,Color.Silver);
        if(i>0)B("Previous",20,601,150,()=>Intro(i-1));
        B("Handbook",184,601,160,()=>Read(i==0&&part>=0?pages[part]:i<3?refs[i]:i==3?7:i==4?14:17,i));
        var next=B(i==6?"Start school":"Next",757,601,244,()=>{if(!CanAdvance(i))return;if(i==6)Play();else Intro(i+1);});
        next.ForeColor=mint;next.Enabled=CanAdvance(i);
        if(!next.Enabled){next.Text="View all four parts";next.BackColor=Color.LightGray;}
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

}
