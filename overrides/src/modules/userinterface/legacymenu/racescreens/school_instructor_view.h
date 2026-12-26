#pragma once
#include <school_demo.h>
#include "school_ghost.h"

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
    clip=Clip{};
    std::string name=std::string("instructor/")+sites[id].file+".csv";
    std::ifstream local((std::string(GfLocalDir())+name).c_str());
    if(local && clip.recording(local))return;
    std::ifstream packaged((std::string(GfDataDir())+name).c_str());
    if(packaged)clip.recording(packaged);
}
static void clearPoints(){
    auto p=GfSchoolEyePoint();
    for(int i=0;i<8192;++i)p[i]=SchoolEyePoint{};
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
        if(!clip.recorded)return;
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
    if(!clip.recorded || !mesh.load()){endGhost();return;}
    if(following && clockTime>clip.length()){
        endGhost();schoolNotice("Demo complete   /   Pause for another pass");return;
    }
    projectGhost(clip.at(clockTime));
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
    if((preview || following) && clip.recorded)ghost();
    if(following){
        box(10,365,326,72,bg);
        line(416,"REPLAY   /   Recorded ghost",gold);
        line(395,moving?"Drive inside the ghost.":"Move off to start the ghost.",white);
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
