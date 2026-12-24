#pragma once
#include "school_eye.h"
#include <school_eye_progress.h>

namespace schoolEye {
static Drill drill;

static void update(double now,const tCarElt& car) {
    auto& p=*GfSchoolEyePoint();
    double vx=car._speed_x, vy=car._speed_y;
    double c=std::cos(car._yaw),s=std::sin(car._yaw);
    auto arc=recognize(car._pos_X,car._pos_Y,vx*c-vy*s,vx*s+vy*c,car._gear);
    drill.sample(now,arc,std::hypot(vx,vy),std::atan2(vy,vx),car._yaw_rate,p.visible);
    p.active=drill.showing;
    if(!p.active || p.x!=drill.x || p.y!=drill.y) p.visible=false;
    p.x=drill.x; p.y=drill.y; p.z=1.5;
}

static std::string binding() {
    const auto& a=schoolActions[1];
    std::string keys=a.key>0?SDL_GetScancodeName(static_cast<SDL_Scancode>(a.key)):"";
    std::string pad;
    if(a.button>=0) {
        if(a.raw) pad="Button "+std::to_string(a.button);
        else if(a.button==SDL_CONTROLLER_BUTTON_RIGHTSHOULDER) pad="RB / R1";
        else if(a.button==SDL_CONTROLLER_BUTTON_LEFTSHOULDER) pad="LB / L1";
        else {
            auto name=SDL_GameControllerGetStringForButton(static_cast<SDL_GameControllerButton>(a.button));
            if(name) pad=name;
        }
    }
    if(!pad.empty()) keys+=(keys.empty()?"":"  |  ")+pad;
    return keys.empty()?"Unassigned - see Settings":keys;
}
static void draw() {
    if(!schoolDonut::available) return;
    using schoolStudent::box;
    float ink[]={.025f,.038f,.064f,.97f}, white[]={1,1,1,1}, mint[]={.27f,1,.75f,1};
    float yellow[]={1,.83f,.16f,1};
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW); glPushMatrix(); glLoadIdentity();
    glDisable(GL_DEPTH_TEST); glDisable(GL_LIGHTING); glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    auto center=[](const std::string& t,int x,int y,int font,float* color) {
        GfuiDrawString(t.c_str(),color,font,x-GfuiFontWidth(font,t.c_str())/2,y);
    };
    if(!drill.active) {
        const auto keys=binding();
        int width=std::max(215,int(GfuiFontWidth(GFUI_FONT_SMALL_C,keys.c_str()))+18);
        box(626-width,387,width,54,ink);
        box(626-width,387,4,54,schoolDonut::enabled?mint:yellow);
        std::string title=schoolDonut::enabled?"Review run":schoolDonut::lesson.note?"Clear feedback":"Start coach";
        if(schoolDonut::shownCue) title="Review ready";
        center(title,626-width/2,416,GFUI_FONT_MEDIUM_C,white);
        center(keys,626-width/2,395,GFUI_FONT_SMALL_C,mint);
    } else {
        auto& p=*GfSchoolEyePoint();
        if(p.active && p.visible && drill.index<5) {
            const int x=int(640*p.u), y=int(480*p.v);
            box(x-15,y-17,30,34,ink);
            box(x-15,y-17,30,3,yellow);
            center(std::string(1,drill.letter()),x,y-9,GFUI_FONT_MEDIUM_C,white);
        }
        std::string line="Eye Lead   /   "+std::to_string(drill.level+1)+" of 3";
        line+="    "+std::to_string(drill.index)+"/5";
        box(409,394,217,39,ink);
        center(line,517,408,GFUI_FONT_SMALL_C,mint);
        std::string tip=drill.last<drill.messageUntil?drill.message:
            !drill.locked?"Hold a donut or Figure 8 on the painted line. Watch for five letters.":"";
        if(!tip.empty()){
            int w=GfuiFontWidth(GFUI_FONT_SMALL_C,tip.c_str())+24;
            box(320-w/2,65,w,31,ink);
            center(tip,320,75,GFUI_FONT_SMALL_C,yellow);
        }
    }
    glPopMatrix(); glPopAttrib();
}
}
