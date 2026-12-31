#pragma once
#include "school_eye.h"
#include <school_eye_progress.h>

namespace schoolEye {
static Drill drill;

static void update(double now,const tCarElt& car) {
    auto& p=*GfSchoolEyePoint();
    double vx=car._speed_x, vy=car._speed_y;
    int area=schoolCampus::circles(car._pos_X,car._pos_Y);
    auto local=schoolCampus::local(area,car._pos_X,car._pos_Y,car._yaw);
    double c=std::cos(local.h),s=std::sin(local.h);
    auto arc=recognize(local.x,local.y,vx*c-vy*s,vx*s+vy*c,car._gear);
    drill.sample(now,arc,length2D(vx,vy),std::atan2(vy,vx),car._yaw_rate,p.visible);
    auto target=schoolCampus::world(area,drill.x,drill.y);
    p.active=drill.showing;
    if(!p.active || p.x!=target.x || p.y!=target.y) p.visible=false;
    p.x=target.x; p.y=target.y; p.z=1.5;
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
        const bool watching=schoolDonut::enabled;
        const bool failed=watching && schoolDonut::session.failed;
        const bool recording=watching && !failed && schoolDonut::session.file.is_open();
        const std::string title=failed?"Log save failed":recording?"RECORDING":
            watching?"Coach on":schoolDonut::lesson.note?"Clear feedback":"Start coach";
        const std::string action=watching?keys+"   Review":keys;
        const int width=std::max(215,std::max(int(GfuiFontWidth(GFUI_FONT_SMALL_C,action.c_str()))+20,
                                            int(GfuiFontWidth(GFUI_FONT_MEDIUM_C,title.c_str()))+45));
        float red[]={.76f,.025f,.08f,1}, error[]={.85f,.19f,.02f,1};
        const int middle=626-width/2;
        box(626-width,387,width,54,ink);
        if(watching) box(626-width,410,width,31,failed?error:red);
        else box(626-width,387,4,54,schoolDonut::lesson.note?mint:yellow);
        if(recording) {
            const float x=middle-GfuiFontWidth(GFUI_FONT_MEDIUM_C,title.c_str())*.5f-7;
            glDisable(GL_TEXTURE_2D);
            glColor4fv(white);
            glBegin(GL_TRIANGLE_FAN);
            glVertex2f(x,425);
            for(int i=0;i<=20;++i) glVertex2f(x+5*std::cos(i*pi/10),425+5*std::sin(i*pi/10));
            glEnd();
        }
        center(title,middle+(recording?8:0),416,GFUI_FONT_MEDIUM_C,white);
        center(action,middle,395,GFUI_FONT_SMALL_C,watching?white:mint);
    } else {
        auto& p=*GfSchoolEyePoint();
        if(p.active && p.visible && drill.index<5) {
            const int x=int(640*p.u), y=int(480*p.v);
            const bool last=drill.finalLetter();
            box(x-15,y-17,30,34,last?yellow:ink);
            box(x-15,y-17,30,3,last?ink:yellow);
            center(std::string(1,drill.letter()),x,y-9,GFUI_FONT_MEDIUM_C,last?ink:white);
        }
        std::string line="Eye Lead   /   "+std::to_string(drill.level+1)+" of 3";
        line+="    "+std::to_string(drill.index)+"/5";
        box(409,394,217,39,ink);
        center(line,517,408,GFUI_FONT_SMALL_C,mint);
        if(drill.index==5)box(409,394,217,3,yellow);
        else if(drill.locked && !drill.first)
            box(409,394,217*float(std::min(1.,drill.arcSinceLetter/drill.interval())),3,mint);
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
