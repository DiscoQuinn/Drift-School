#pragma once
#include <school_demo.h>

namespace schoolDemo {
static Clip clip;
static int station=Intro, localPhase=-1, nearby=-1;
static bool preview=false;
static bool following=false, pending=false, moving=false;
static double began=0, clockTime=0, stillSince=-1;
static int lastSpot=-2;
static const char* names[]={"1   SETUP","2   INITIATION","3   CONTROL","4   EXIT"};
static const char* question[]={
    "Where do you want to enter the bend?",
    "When does the rear start to slide?",
    "Can you hold the same arc?",
    "Where do you want the car to go next?"};
static const char* suggestion[]={
    "Choose your line and speed before turning in.",
    "Watch the nose turn. Catch the slide with steering.",
    "Look further ahead. Balance the throttle with soft hands.",
    "Ease out of the throttle and unwind as grip returns."};
static void loadClip(int id){
    station=id;
    clip.guide(id);
    std::string name=std::string("instructor/")+sites[id].file+".txt";
    std::ifstream local((std::string(GfLocalDir())+name).c_str());
    if(local && clip.read(local))return;
    std::ifstream packaged((std::string(GfDataDir())+name).c_str());
    if(packaged)clip.read(packaged);
}
static void clearPoints(){
    auto p=GfSchoolEyePoint();
    for(int i=0;i<33;++i)p[i]=SchoolEyePoint{};
}
static void endGhost(){
    if(following)clearPoints();
    following=moving=false;
}
static void reset(){
    preview=false;
    nearby=localPhase=-1;lastSpot=-2;stillSince=-1;
    clearPoints();
    following=pending;pending=moving=false;
}
static void updateStop(double now,const tCarElt& car){
    nearby=localPhase=-1;
    int b=bay(car._pos_X,car._pos_Y),part=phase(car._pos_X,car._pos_Y);
    int spot=b>=0?b:part>=0?10+part:-1;
    if(distance2D(car._speed_x,car._speed_y)>.28 || spot<0 || schoolDonut::enabled ||
       schoolDonut::lesson.note || schoolEye::drill.active || following){
        stillSince=-1;return;
    }
    if(stillSince<0 || lastSpot!=spot || now<stillSince){lastSpot=spot;stillSince=now;}
    if(now-stillSince>.65){nearby=b;localPhase=part;}
}
// Shared renderer projection slots. A translucent coupe follows a world pose,
// without adding a second physics car or a collision participant.
static void prepare(double now,const tCarElt& car){
    updateStop(now,car);
    // The first pass is visible from the welcome bay. Driving away clears it.
    if(!following && nearby==Intro){
        if(!preview){loadClip(Intro);preview=true;began=now;}
        clockTime=std::fmod(now-began,clip.length()+1.2);
    }else if(!following){
        if(preview){clearPoints();preview=false;}
        return;
    }
    if(schoolEye::drill.active || schoolDonut::enabled || schoolDonut::lesson.note){
        endGhost();return;
    }
    if(following && !moving && distance2D(car._speed_x,car._speed_y)>.5){moving=true;began=now;}
    if(following)clockTime=moving?std::max(0.,now-began):0.;
    // Let a standing start build speed instead of jumping straight to line speed.
    // The original timing of an actual recording is never changed.
    if(following && !clip.recorded){
        const double ramp=station==Manji?3.:2.;
        clockTime=clockTime<ramp?clockTime*clockTime/(2*ramp):clockTime-ramp/2;
    }
    if(following && clockTime>clip.length()){
        if(!clip.recorded && (station==Donut || station==Eight))clockTime=std::fmod(clockTime,clip.length());
        else{endGhost();schoolNotice("Demo complete   /   Pause for another pass");return;}
    }
    auto f=clip.at(clockTime);
    auto p=GfSchoolEyePoint();
    p[0].active=true;
    double c=std::cos(f.yaw),s=std::sin(f.yaw);
    auto mark=[&](int i,double x,double y,double z){
        p[i]={f.x+c*x-s*y,f.y+s*x+c*y,z,0,0,true,false};
    };
    // Longitudinal sections give a short hood, roof and sloping hatch.
    double xs[]={-2.15,-1.64,-.55,.48,1.27,2.15};
    double zs[]={.78,.99,1.31,1.32,.82,.59};
    for(int i=0;i<6;i++){
        double w=i==0||i==5?.76:.91, roof=i==2||i==3?.64:w;
        mark(1+i*4,xs[i],-w,.19);mark(2+i*4,xs[i],-roof,zs[i]);
        mark(3+i*4,xs[i],roof,zs[i]);mark(4+i*4,xs[i],w,.19);
    }
    for(int i=0;i<4;i++){
        double x=i<2?-1.32:1.32,y=i%2?.93:-.93;
        mark(25+i*2,x-.32,y,.33);mark(26+i*2,x+.32,y,.33);
    }
}
static void ghost(){
    auto p=GfSchoolEyePoint();
    auto vertex=[&](int i){glVertex2f(float(640*p[i].u),float(480*p[i].v));};
    glDisable(GL_TEXTURE_2D);
    auto face=[&](int a,int b,int c,int d,bool glass){
        if(!(p[a].visible&&p[b].visible&&p[c].visible&&p[d].visible))return;
        if(glass)glColor4f(.05f,.32f,.55f,.24f);
        else glColor4f(.05f,.93f,1,.13f);
        glBegin(GL_QUADS);vertex(a);vertex(b);vertex(c);vertex(d);glEnd();
        glColor4f(.42f,1,1,.68f);
        glBegin(GL_LINE_LOOP);vertex(a);vertex(b);vertex(c);vertex(d);glEnd();
    };
    for(int i=1;i<21;i+=4)
        for(int j=0;j<3;j++)face(i+j,i+j+1,i+j+5,i+j+4,j==1&&(i==5||i==13));
    face(1,2,3,4,false);face(21,22,23,24,false);
    glLineWidth(4);glColor4f(1,.84f,.11f,.95f);
    glBegin(GL_LINES);
    for(int i=25;i<=31;i+=2)if(p[i].visible&&p[i+1].visible){vertex(i);vertex(i+1);}
    glEnd();
}
static void hud(){
    if(!following && nearby<0 && localPhase<0)return;
    if(schoolDonut::enabled || schoolDonut::lesson.note || schoolEye::drill.active)return;
    using schoolStudent::box;
    float bg[]={.022f,.028f,.04f,.94f},white[]={1,1,1,1},gold[]={1,.83f,.13f,1};
    float colors[][4]={{.13f,.69f,1,1},{0,1,1,1},{.23f,1,.4f,1},{1,.83f,.1f,1}};
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_COLOR_BUFFER_BIT|GL_LINE_BIT);
    glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
    glDisable(GL_DEPTH_TEST);glDisable(GL_LIGHTING);glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    auto line=[](int y,const char* s,float* color){GfuiDrawString(s,color,GFUI_FONT_SMALL_C,21,y);};
    if(preview || following)ghost();
    if(following){
        box(10,365,326,72,bg);
        line(416,clip.recorded?"INSTRUCTOR   /   Recorded ghost":"DEMO   /   Illustrated line",gold);
        line(395,moving?"Drive inside the outline.":"Move off to start the ghost.",white);
        line(375,"Pause   /   End ghost",white);
    }else if(localPhase>=0){
        box(10,306,377,130,bg);box(10,432,377,4,colors[localPhase]);
        line(410,names[localPhase],colors[localPhase]);line(384,question[localPhase],white);
        line(362,suggestion[localPhase],white);line(324,"Enter or Pause > Instructor   /   Watch this part",gold);
    }else{
        box(10,326,374,110,bg);box(10,432,374,4,gold);
        line(410,sites[nearby].name,gold);
        std::string guide=sites[nearby].guide;
        auto split=guide.find(". ");
        line(388,guide.substr(0,split+1).c_str(),white);
        line(370,guide.substr(split+2).c_str(),white);
        line(340,"Enter or Pause > Instructor   /   Drive away to close",gold);
    }
    glPopMatrix();glPopAttrib();
}
}
