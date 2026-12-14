#pragma once
namespace schoolStudent {
static bool enabled=true;
static void load(){
    int value=1;
    std::ifstream file((std::string(GfLocalDir())+"config/student-inputs.txt").c_str());
    enabled=!(file>>value)||value!=0;
}
static void box(float x,float y,float w,float h,float* color){
    glDisable(GL_TEXTURE_2D); glColor4fv(color);
    glBegin(GL_QUADS);glVertex2f(x,y);glVertex2f(x+w,y);glVertex2f(x+w,y+h);glVertex2f(x,y+h);glEnd();
}
static void draw(const tCarElt& c){
    if(!enabled&&!schoolDonut::lesson.note)return;
    float bg[]={.012f,.014f,.025f,.94f},white[]={1,1,1,1},gray[]={.18f,.2f,.23f,1},muted[]={.78f,.83f,.87f,1};
    float blue[]={.08f,.72f,1,1},cyan[]={0,1,1,1},green[]={.1f,1,.43f,1},red[]={1,.3f,.26f,1},gold[]={1,.86f,.08f,1};
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
    glDisable(GL_DEPTH_TEST);glDisable(GL_LIGHTING);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    auto label=[](int x,int y,const std::string& str,float* color){GfuiDrawString(str.c_str(),color,GFUI_FONT_SMALL_C,x,y);};
    if(schoolDonut::lesson.note){
        const auto& b=schoolDonut::feedback;
        box(9,148,622,226,bg);box(433,160,1,200,gray);
        label(20,351,b.name+"   /   "+b.score,b.score.find("0/10")==0?red:white);
        const char* titles[]={"Setup","Initiation","Control","Exit / link","Next run"};
        const std::string* tips[]={&b.setup,&b.start,&b.balance,&b.exit,&b.next};
        float* ink[]={blue,cyan,green,gold,white};
        for(int i=0;i<5;i++){
            int y=322-37*i;box(20,float(y),4,12,ink[i]);label(30,y,titles[i],ink[i]);label(30,y-15,*tips[i],white);
        }
        label(445,351,"Run data",muted);
        for(int i=0;i<8;i++)label(445,322-21*i,b.data[i],muted);
    } else {
        const auto& p=c.priv;
        box(9,10,151,95,bg);
        double values[]={p.schoolClutchInput,p.schoolBrakeInput,p.schoolThrottleMapped};
        float* fill[]={blue,red,green};const char* words[]={"Clutch","Brake","Gas"};
        for(int i=0;i<3;i++){
            float x=25.f+49*i;
            box(x,32,19,40,gray);box(x,32,19,40*float(std::max(0.,std::min(1.,values[i]))),fill[i]);
            label(int(x)-10,15,words[i],white);
        }
        float steer=float(std::max(-1.,std::min(1.,p.schoolSteerInput)));
        label(15,82,"Steer",white);box(60,85,88,6,gray);
        box(104-44*std::max(0.f,steer),85,44*std::abs(steer),6,cyan);box(103,81,2,14,white);
    }
    glPopMatrix();glPopAttrib();
}
}
