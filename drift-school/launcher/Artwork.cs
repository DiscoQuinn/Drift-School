using System;
using System.IO;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Drawing.Text;

static class Art {
    // Representative solid fills from the original handbook, book-07.jpg.
    // Keep the existing home cover stripes independent of the teaching diagram.
    static readonly Color[] phases={Color.FromArgb(0,182,255),Color.FromArgb(0,254,254),
                                    Color.FromArgb(0,255,65),Color.FromArgb(255,229,1)};
    static readonly Color[] coverStripes={Color.DeepSkyBlue,Color.Cyan,Color.SpringGreen,Color.Gold};
    internal static Color Phase(int index){return phases[index];}
    static Color[] colors={Color.FromArgb(168,145,255),Color.FromArgb(177,232,166),Color.FromArgb(125,227,225),Color.FromArgb(255,173,67)};
    static string[] skills={"Donuts","Figure 8s","Full Corner","Manji"};
    static void Text(Graphics g,string s,float x,float y,float size,Color color,bool bold=true){
        using(var f=new Font("Arial",size,bold?FontStyle.Bold|FontStyle.Italic:FontStyle.Regular,GraphicsUnit.Pixel))
        using(var brush=new SolidBrush(color))g.DrawString(s,f,brush,x,y);
    }
    static void Grid(Graphics g){
        g.Clear(Color.Black);g.SmoothingMode=SmoothingMode.AntiAlias;g.TextRenderingHint=TextRenderingHint.AntiAliasGridFit;g.InterpolationMode=InterpolationMode.HighQualityBicubic;
        using(var p=new Pen(Color.FromArgb(50,53,58),1.4f)){
            for(int i=-28;i<=28;i++)g.DrawLine(p,600+24*i,0,600+i*94,930);
            for(int i=0;i<=21;i++)g.DrawLine(p,0,2*i*i,1200,2*i*i);
        }
    }
    static void Stripe(Graphics g,float x,float y,float w,float h,Color c){
        using(var b=new SolidBrush(c))g.FillPolygon(b,new[]{new PointF(x+h,y),new PointF(x+w,y),new PointF(x+w-h,y+h),new PointF(x,y+h)});
    }
    static void Car(Graphics g,float x,float y,float deg){
        var state=g.Save();g.TranslateTransform(x,y);g.RotateTransform(deg);
        using(var shadow=new SolidBrush(Color.FromArgb(100,0,0,0)))g.FillEllipse(shadow,-56,-25,119,62);
        g.FillRectangle(Brushes.Black,-39,-32,72,64);
        using(var p=new GraphicsPath()){
            p.AddPolygon(new[]{new Point(-56,-22),new Point(-48,-28),new Point(39,-28),new Point(55,-20),new Point(55,20),new Point(39,28),new Point(-48,28),new Point(-56,22)});
            g.FillPath(Brushes.Red,p);g.DrawPath(Pens.DarkRed,p);
        }
        g.FillRectangle(Brushes.Maroon,-49,-22,9,44);g.FillRectangle(Brushes.DarkSlateGray,-33,-24,58,48);
        g.FillRectangle(Brushes.LightSkyBlue,7,-20,13,40);g.FillRectangle(Brushes.Crimson,-24,-20,30,40);
        g.FillRectangle(Brushes.OrangeRed,29,-20,15,40);g.FillRectangle(Brushes.White,47,-20,6,13);g.FillRectangle(Brushes.White,47,7,6,13);
        g.Restore(state);
    }
    static void Arrow(Graphics g,float x,float y,float deg,Color c){
        var state=g.Save();g.TranslateTransform(x,y);g.RotateTransform(deg);
        using(var brush=new SolidBrush(c))g.FillPolygon(brush,new[]{new Point(-16,-18),new Point(22,0),new Point(-16,18),new Point(-8,0)});
        g.Restore(state);
    }
    static void Badge(Graphics g,Image page,int i,float x,float y,float r){
        var state=g.Save();
        g.FillEllipse(Brushes.Black,x-r+5,y-r+9,r*2,r*2);
        g.FillEllipse(Brushes.White,x-r-4,y-r-4,r*2+8,r*2+8);
        using(var path=new GraphicsPath()){
            path.AddEllipse(x-r,y-r,r*2,r*2);g.SetClip(path,CombineMode.Intersect);
            if(i<3){
                int[] cx={297,115,297},cy={196,341,471};
                float scale=page.Width/1050f;
                g.DrawImage(page,new RectangleF(x-r,y-r,r*2,r*2),new RectangleF((cx[i]-89)*scale,(cy[i]-89)*scale,178*scale,178*scale),GraphicsUnit.Pixel);
            }else{
                g.TranslateTransform(x,y);g.ScaleTransform(r/100,r/100);g.RotateTransform(-16);
                g.ClearClipped(colors[i]);
                using(var p=new Pen(Color.FromArgb(169,72,8),14)){
                    g.DrawBezier(p,-96,49,-45,-31,34,114,96,10);
                    g.DrawBezier(p,-96,77,-45,-3,34,142,96,38);
                }
                Text(g,"Manji",-81,-58,52,Color.Maroon);Text(g,"Manji",-84,-61,52,Color.White);
                Text(g,"SpeedHero",-55,-5,20,Color.Black);
            }
        }
        g.Restore(state);
    }
    static void ClearClipped(this Graphics g,Color color){using(var b=new SolidBrush(color))g.FillRectangle(b,-150,-150,300,300);}
    static void Lesson(Graphics g,bool waves){
        Grid(g);Text(g,"HOW TO",26,15,78,colors[waves?3:2]);Text(g,waves?"Manji":"Full Corner",412,15,78,Color.White);
        Text(g,waves?"SIMULATOR DRILL     /     Rhythm and momentum":"LEVEL 1",35,118,32,Color.White,false);
        if(!waves){
            using(var path=new GraphicsPath()){
                path.AddLine(273,755,273,510);path.AddArc(273,210,654,600,180,180);path.AddLine(927,510,927,755);
                using(var p=new Pen(Color.White,188))g.DrawPath(p,path);
                using(var p=new Pen(Color.FromArgb(54,58,66),178))g.DrawPath(p,path);
            }
            PointF[] pts={new PointF(221,752),new PointF(228,520),new PointF(310,354),new PointF(600,266),new PointF(882,348),new PointF(966,517),new PointF(976,750)};
            for(int i=0;i<6;i++){
                var p0=pts[Math.Max(0,i-1)];var p1=pts[i];var p2=pts[i+1];var p3=pts[Math.Min(6,i+2)];
                using(var p=new Pen(phases[i==0?0:i==1?1:i<5?2:3],10))
                    g.DrawBezier(p,p1,new PointF(p1.X+(p2.X-p0.X)/6,p1.Y+(p2.Y-p0.Y)/6),new PointF(p2.X-(p3.X-p1.X)/6,p2.Y-(p3.Y-p1.Y)/6),p2);
            }
            Car(g,222,681,-90);Car(g,252,441,-43);Car(g,600,266,26);Car(g,940,434,87);Car(g,975,679,90);
            Arrow(g,226,580,-88,phases[0]);Arrow(g,365,320,-25,phases[1]);Arrow(g,812,311,24,phases[2]);Arrow(g,974,580,90,phases[3]);
            Text(g,"1  Setup",20,626,32,phases[0]);Text(g,"2  Initiation",9,360,28,phases[1]);
            Text(g,"3  Control",465,436,48,phases[2]);Text(g,"Aim for the inside",447,511,36,Color.White,false);
            Text(g,"then open your line.",428,558,36,Color.White,false);Text(g,"4  Exit",1035,623,34,phases[3]);
        }else{
            g.FillRectangle(Brushes.DarkSlateGray,0,260,1200,390);
            using(var p=new Pen(Color.LightGray,4)){p.DashStyle=DashStyle.Dash;g.DrawLine(p,0,455,1200,455);}
            for(int k=0;k<5;k++){
                int x=120+240*k,y=k%2==0?321:589;
                g.FillEllipse(Brushes.Black,x-24,434,48,48);g.FillEllipse(Brushes.DodgerBlue,x-21,434,42,42);g.FillEllipse(Brushes.White,x-12,443,24,24);
                if(k<4)using(var p=new Pen(k%2==0?Color.Gold:Color.Cyan,10))
                    g.DrawBezier(p,x,y,x+101,y,x+139,910-y,x+240,910-y);
                Car(g,x,y,k%2==0?25:-25);
                if(k<4)Arrow(g,x+120,455,k%2==0?61:-61,k%2==0?Color.Gold:Color.Cyan);
            }
            Text(g,"SET UP",51,190,44,Color.White);Text(g,"CATCH",521,190,44,mint);Text(g,"REPEAT",974,190,44,Color.White);
            Text(g,"TRANSITION",211,674,46,Color.Gold);Text(g,"TRANSITION",696,674,46,Color.Cyan);
            Text(g,"Switch halfway between the cones.",307,750,36,Color.White,false);
        }
        Stripe(g,0,824,1200,75,colors[waves?3:2]);Text(g,waves?"Keep the car moving as you change sides.":"Start wide. Catch the slide. Unwind into grip.",104,833,43,Color.Black);
    }
    static Color mint=Color.SpringGreen;
    static void Tree(Graphics g,Image page){
        Grid(g);Text(g,"SKILLS TREE",43,12,70,colors[0]);Text(g,"Level 1",661,13,68,Color.White);
        using(var p=new Pen(Color.Gold,9)){
            g.DrawLine(p,580,244,580,530);g.DrawLine(p,580,505,248,666);g.DrawLine(p,580,505,914,666);
        }
        int[] xx={580,580,248,914}, yy={212,475,654,654};
        for(int i=0;i<4;i++){
            Badge(g,page,i,xx[i],yy[i],99);
        }
        Text(g,"01   Balance",738,182,42,colors[0]);Text(g,"02   Link",738,432,42,colors[1]);
        Text(g,"03   Full Corner",74,775,40,colors[2]);Text(g,"04   Manji",799,775,40,colors[3]);
    }
    // The handbook illustration has no empty space for live controls.
    // Use the game's 640 x 480 canvas, drawn at double resolution.
    // Printed on the native 640 x 480 menu canvas at twice its resolution.
    // A car's nose is +X in Car(). Use the route tangent in screen coordinates.
    static void Route(Graphics g,PointF[] points,int at,bool intro){
        using(var edge=new Pen(Color.FromArgb(53,75,91),15))
        using(var road=new Pen(Color.FromArgb(27,39,53),12))
        using(var line=new Pen(intro?Color.Black:Color.Cyan,1.5f)){
            edge.LineJoin=road.LineJoin=LineJoin.Round;
            g.DrawLines(edge,points);g.DrawLines(road,points);
            if(intro)for(int j=0;j<4;j++){
                int[] cuts={0,21,32,55,69};
                using(var band=new Pen(phases[j],12)){
                    band.LineJoin=LineJoin.Round;
                    var segment=new PointF[cuts[j+1]-cuts[j]+1];
                    Array.Copy(points,cuts[j],segment,0,segment.Length);
                    g.DrawLines(band,segment);
                }
            }
            line.DashStyle=DashStyle.Dash;g.DrawLines(line,points);
        }
        PointF a=points[at-1],b=points[at+1],p=points[at];
        float angle=(float)(Math.Atan2(b.Y-a.Y,b.X-a.X)*180/Math.PI);
        var save=g.Save();g.TranslateTransform(p.X,p.Y);g.ScaleTransform(.22f,.22f);
        Car(g,0,0,angle);g.Restore(save);
    }
    static void Station(Graphics g,int i){
        var state=g.Save();
        g.TranslateTransform(290+130*(i%3),140+155*(i/3));
        using(var tile=new SolidBrush(Color.FromArgb(22,30,41)))
            g.FillRectangle(tile,-60,-50,120,133);
        if(i==0){
            var p=new PointF[70];
            for(int s=0;s<p.Length;s++){
                double t=Math.Min(Math.PI/2,Math.Max(0,(s-27)/18.0));
                p[s]=new PointF((float)(-40+1.8*(Math.Min(s,27)+18*Math.Sin(t))),
                    (float)(-27+1.8*(18-18*Math.Cos(t)+Math.Max(0,s-27-9*Math.PI))));
            }
            Route(g,p,17,true);
        }else if(i==1 || i==2){
            int rings=i==1?1:2;
            int r=rings==1?33:23;
            var p=new PointF[96*rings+1];
            for(int k=0;k<rings;k++){
                int cx=rings==1?0:k==0?-r:r;
                for(int n=0;n<=96;n++){
                    double t=n*Math.PI/48;
                    p[96*k+n]=new PointF(cx+(float)((k==0?r:-r)*Math.Cos(t)),(float)(r*Math.Sin(t)));
                }
                g.FillEllipse(Brushes.OrangeRed,cx-5,-5,10,10);
                g.FillEllipse(Brushes.White,cx-2,-2,4,4);
            }
            Route(g,p,81,false);
        }else if(i==3){
            var p=new PointF[101];
            for(int n=0;n<=100;n++)p[n]=new PointF(n-50,(float)(-23*Math.Sin(n*Math.PI/50)));
            Route(g,p,29,false);
        }else{
            // Enter from below. Negative screen X is the driver's left.
            int side=i==4?-1:1;
            var p=new PointF[61];
            for(int n=0;n<=60;n++){
                double t=Math.Min(1,Math.Max(0,(n-15)/30.0))*Math.PI/2;
                p[n]=new PointF(side*(float)(-31+37*(1-Math.Cos(t))+2*Math.Max(0,n-45)),
                    (float)(36-2*Math.Min(n,15)-37*Math.Sin(t)));
            }
            Route(g,p,30,false);
        }
        g.Restore(state);
    }
    static void MenuPlates(string dest){
        using(var bmp=new Bitmap(1280,960))
        using(var g=Graphics.FromImage(bmp))
        using(var panel=new SolidBrush(Color.FromArgb(21,29,39)))
        using(var rule=new Pen(Color.FromArgb(56,73,90),1)){
            g.ScaleTransform(2,2);g.SmoothingMode=SmoothingMode.AntiAlias;
            g.TextRenderingHint=TextRenderingHint.AntiAliasGridFit;
            g.Clear(Color.FromArgb(12,17,24));
            for(int j=0;j<4;j++)Stripe(g,478+j*33,27,38,10,phases[j]);
            g.DrawLine(rule,24,53,616,53);g.DrawLine(rule,24,421,616,421);
            bmp.Save(Path.Combine(dest,"school-secondary.png"),ImageFormat.Png);
            g.FillRectangle(panel,20,96,600,293);
            g.FillRectangle(panel,20,394,600,23);
            g.FillRectangle(Brushes.Cyan,20,394,3,23);
            bmp.Save(Path.Combine(dest,"school-options.png"),ImageFormat.Png);
            g.Clear(Color.FromArgb(12,17,24));
            Text(g,"SPEEDHERO    /    DRIFT SCHOOL",25,15,12,Color.Cyan);
            Text(g,"PAUSED",22,34,36,Color.White);
            g.DrawLine(rule,215,90,215,378);
            g.DrawLine(rule,24,395,616,395);
            for(int n=0;n<6;n++)g.FillRectangle(n==0?Brushes.Gold:panel,22,97+n*49,4,34);
            bmp.Save(Path.Combine(dest,"school-pause.png"),ImageFormat.Png);
            Text(g,"GO TO A STATION",231,49,16,Color.White);
            for(int i=0;i<6;i++)Station(g,i);
            bmp.Save(Path.Combine(dest,"school-stations.png"),ImageFormat.Png);
        }
    }
    static void GameTree(Image page,string dest){
        using(var bitmap=new Bitmap(1280,960))
        using(var g=Graphics.FromImage(bitmap)){
            g.ScaleTransform(1280f/1200,960f/930);
            Grid(g);
            g.ResetTransform();
            g.ScaleTransform(2,2);
            g.Clear(Color.FromArgb(12,17,24));
            Text(g,"SKILLS TREE",21,10,32,Color.White);
            Text(g,"LEVEL 1",516,20,19,Color.Cyan);
            Text(g,"Earn a sticker with five scores of 8/10 or higher in a row on the same variation.",23,51,14,Color.Gainsboro,false);
            for(int j=0;j<4;j++)Stripe(g,429+j*18,26,21,9,colors[j]);
            // Branch at the Figure 8. Wires pass behind the sticker edges.
            using(var p=new Pen(Color.FromArgb(91,123,146),2)){
                g.DrawLine(p,104,190,298,190);
                g.DrawLine(p,298,190,390,190);
                g.DrawLines(p,new[]{new Point(390,190),new Point(440,121),new Point(520,121)});
                g.DrawLines(p,new[]{new Point(390,190),new Point(440,270),new Point(520,270)});
            }
            int[] xs={104,298,520,520},ys={190,190,121,270};
            for(int i=0;i<4;i++){
                int x=xs[i],y=ys[i];
                using(var card=new SolidBrush(Color.FromArgb(24,33,44)))
                    g.FillRectangle(card,x-83,y-41,166,139);
                Badge(g,page,i,x,y,36);
                string name="0"+(i+1)+"   "+skills[i];
                using(var font=new Font("Arial",18,FontStyle.Bold|FontStyle.Italic,GraphicsUnit.Pixel))
                    Text(g,name,x-g.MeasureString(name,font).Width/2,y+46,18,Color.White);
            }
            using(var fill=new SolidBrush(Color.FromArgb(20,25,34)))
                g.FillRectangle(fill,22,372,596,43);
            g.FillRectangle(Brushes.Gold,22,372,4,43);
            Text(g,"Eye Lead Time",37,382,18,Color.Gold);
            Text(g,"Complete all three levels",193,386,13,Color.White,false);
            bitmap.Save(Path.Combine(dest,"school-tree.png"),ImageFormat.Png);
        }
        using(var slot=new Bitmap(100,100))
        using(var g=Graphics.FromImage(slot)){
            g.SmoothingMode=SmoothingMode.AntiAlias;
            g.FillEllipse(Brushes.Black,1,1,98,98);
            using(var edge=new Pen(Color.FromArgb(155,166,184),8))
                g.DrawEllipse(edge,11,11,78,78);
            slot.Save(Path.Combine(dest,"school-slot.png"),ImageFormat.Png);
        }
    }
    public static void Generate(string root,string dest){
        var folder=Path.Combine(root,"Handbook");
        using(var page=Image.FromFile(Path.Combine(folder,"book-17.jpg")))
        using(var cover=Image.FromFile(Path.Combine(folder,"book-01.jpg")))
        using(var bmp=new Bitmap(1200,930))
        using(var g=Graphics.FromImage(bmp)){
            Lesson(g,false);bmp.Save(Path.Combine(folder,"corner.png"),ImageFormat.Png);
            Lesson(g,true);bmp.Save(Path.Combine(folder,"manji.png"),ImageFormat.Png);
            Tree(g,page);bmp.Save(Path.Combine(folder,"skills.png"),ImageFormat.Png);
            GameTree(page,dest);
            MenuPlates(dest);
            Grid(g);
            for(int j=0;j<4;j++)Stripe(g,775+j*104,23,132,17,coverStripes[j]);
            bmp.Save(Path.Combine(dest,"school-grid.png"),ImageFormat.Png);
            // In-game contents page. Use the same 640 x 480 coordinates as
            // MainMenuInit. Keep the launcher artwork independent.
            using(var home=new Bitmap(1280,960))
            using(var canvas=Graphics.FromImage(home)){
                canvas.ScaleTransform(2,2);
                Grid(canvas);
                var clip=canvas.Save();
                canvas.SetClip(new Rectangle(0,0,262,397));
                canvas.DrawImage(cover,new Rectangle(-15,0,513,397));
                canvas.Restore(clip);
                canvas.FillRectangle(Brushes.Black,0,397,640,83);
                Text(canvas,"SpeedHero",14,405,25,Color.White);
                Text(canvas,School.BuildVersion,192,415,12,Color.DeepSkyBlue,false);
                using(var rule=new Pen(Color.FromArgb(62,69,76),1)){
                    canvas.DrawLine(rule,262,0,262,397);
                    canvas.DrawLine(rule,285,83,618,83);
                    canvas.DrawLine(rule,285,332,618,332);
                }
                // Handbook contents stripes (book-02), independent of badge and phase colours.
                Color cornerTab=Color.FromArgb(2,55,249);
                Color[] tabs={Color.White,Color.FromArgb(210,0,255),Color.FromArgb(123,0,199),
                              cornerTab,cornerTab,Color.FromArgb(255,98,1)};
                for(int j=0;j<tabs.Length;j++)Stripe(canvas,535,103+40*j,125,14,tabs[j]);
                home.Save(Path.Combine(dest,"school-home.png"),ImageFormat.Png);
            }
            using(var tick=new Bitmap(100,100))
            using(var h=Graphics.FromImage(tick)){
                h.SmoothingMode=SmoothingMode.AntiAlias;h.FillEllipse(Brushes.Black,1,1,98,98);
                h.FillEllipse(Brushes.SpringGreen,6,6,88,88);using(var p=new Pen(Color.Black,12))h.DrawLines(p,new[]{new Point(23,48),new Point(43,69),new Point(77,31)});
                tick.Save(Path.Combine(dest,"school-check.png"),ImageFormat.Png);
            }
        }
    }
}