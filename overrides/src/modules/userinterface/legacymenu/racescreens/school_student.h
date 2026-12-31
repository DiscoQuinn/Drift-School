#pragma once
#include "school_controls_art.h"
#include <school_hud_steering.h>
namespace schoolStudent {
static bool enabled=true;
static int hudScale=100;
static void load(){
    int value=1;
    std::ifstream file((std::string(GfLocalDir())+"config/student-inputs.txt").c_str());
    enabled=!(file>>value)||value!=0;
    std::ifstream scale((std::string(GfLocalDir())+"config/input-hud-scale.txt").c_str());
    int percent=100;
    hudScale=(scale>>percent) && (percent==80 || percent==120)?percent:100;
}
static void box(float x,float y,float w,float h,float* color){
    glDisable(GL_TEXTURE_2D); glColor4fv(color);
    glBegin(GL_QUADS);glVertex2f(x,y);glVertex2f(x+w,y);glVertex2f(x+w,y+h);glVertex2f(x,y+h);glEnd();
}
static void draw(const tCarElt& c,double replayLock=0){
    if(!enabled&&!schoolDonut::lesson.note)return;
    float bg[]={.012f,.014f,.025f,.94f},white[]={1,1,1,1},gray[]={.18f,.2f,.23f,1},muted[]={.78f,.83f,.87f,1};
    float blue[]={.08f,.72f,1,1},cyan[]={0,1,1,1},green[]={.1f,1,.43f,1},red[]={1,.3f,.26f,1},gold[]={1,.86f,.08f,1};
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
    glDisable(GL_DEPTH_TEST);glDisable(GL_LIGHTING);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    auto label=[](int x,int y,const std::string& str,float* color){GfuiDrawString(str.c_str(),color,GFUI_FONT_SMALL_C,x,y);};
    if(schoolDonut::lesson.note){
        const auto& b=schoolDonut::feedback;
        box(9,71,622,310,bg);box(431,80,1,291,gray);
        float amber[]={1,.71f,.17f,1},shade[]={.26f,.16f,.035f,1};
        label(20,360,b.name+"   /   "+b.score,b.score.find("0/10")==0?red:white);
        const char* titles[]={"Setup","Initiation","Control","Exit / link"};
        const std::string* tips[]={&b.setup,&b.start,&b.balance,&b.exit};
        float* ink[]={blue,cyan,green,gold};
        auto wrap=[&](int y,const std::string& line,float* color){
            size_t pos=line.size();
            while(pos>0 && GfuiFontWidth(GFUI_FONT_SMALL_C,line.substr(0,pos).c_str())>391){
                auto next=line.rfind(' ',pos-1);
                if(next==std::string::npos)break;
                pos=next;
            }
            label(30,y,line.substr(0,pos),color);
            if(pos<line.size())label(30,y-13,line.substr(pos+1),color);
        };
        for(int i=0;i<4;i++){
            int y=338-44*i;
            if(i==b.phase){
                box(16,float(y-31),409,44,shade);
                label(145,y,b.reason,amber);
            }
            box(20,float(y),4,12,ink[i]);label(30,y,titles[i],ink[i]);wrap(y-14,*tips[i],white);
        }
        if(!b.perfect)wrap(159,b.question,cyan);
        wrap(126,b.next,green);
        if(!b.progress.empty())label(30,86,b.progress,white);
        if(b.phase>=0)label(444,155,"Gold = main problem",amber);
        label(444,360,"Run data",muted);
        for(int i=0;i<8;i++)label(444,331-21*i,b.data[i],muted);
        label(444,92,"Tap coach to clear",white);
    } else {
        const auto& p=c.priv;
        // The legacy canvas is 640 x 480 stretched across the window.
        // Correct only the illustration's aspect. Leave other HUD elements alone.
        GLint viewport[4];glGetIntegerv(GL_VIEWPORT,viewport);
        double aspect=viewport[2]>0 && viewport[3]>0?double(viewport[2])/viewport[3]:4./3.;
        // Medium occupies one sixth of a 16:9 display. Limit height on ultrawide.
        const double h=std::min(96.,(480./6.)*aspect*9./16.)*hudScale/100.;
        const double w=h*640./480./aspect*16./9.;
        glDisable(GL_TEXTURE_2D);
        glDisable(GL_CULL_FACE);
        glTranslated(9,10+h,0);
        glScaled(w/640,-h/360,1);
        const double lock=replayLock>0?replayLock:schoolHud::liveLock(c._steerLock);
        const double steer=schoolHud::position(p.wheel[FRNT_RGT].relPos.az,
                                              p.wheel[FRNT_LFT].relPos.az,lock);
        schoolControls::draw(steer,p.schoolSteerInput,p.schoolClutchInput,p.schoolBrakeInput,
                             p.schoolThrottleMapped,p.schoolHandbrakeDown?1.:0.);
    }
    glPopMatrix();glPopAttrib();
}
}
