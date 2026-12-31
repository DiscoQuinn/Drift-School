#pragma once
#include <school_demo.h>
#include "school_ghost.h"

namespace schoolDemo {
static Clip clip;
static int station=Intro, localPhase=-1, nearby=-1;
static bool preview=false, approachingIntro=false;
static bool following=false, pending=false, moving=false;
static double began=0, clockTime=0, stillSince=-1;
static int lastSpot=-2;
static const char* names[]={"1   SETUP","2   INITIATION","3   CONTROL","4   EXIT"};
// Shared lines fit both the driving card and the Instructor menu.
static const char* hints[][4]={
    {"Set up your momentum and angle of approach",
     "to the corner. Choose your line and speed",
     "before turning in.",""},
    {"Initiation is when the rear tires lose traction.",
     "How will you initiate? A flick, a handbrake",
     "pull, a clutch kick or something else?",
     "Countersteer quickly to catch the slide!"},
    {"Can you hold the same line? Did you bring",
     "the right momentum into the drift?",
     "Look ahead, balance the throttle and",
     "be gentle with the steering."},
    {"Where do you want the car to go next?",
     "Ease out of the throttle and unwind as grip returns.","",""}
};
static Parking grid;
static int choice=-1;
static int promptButton=-1;
static const char* const tips[Stations][4]={
    {"Choose your approach on blue. Break rear grip","on cyan and catch the slide. Balance through","green. Unwind on yellow. Stop on any colour","to watch that part of the drift."},
    {"Start on the inner white ring in first gear.","Look further ahead along the ring. Ease off","the power after the catch and use gentle","steering to hold the same radius."},
    {"Use the two inner rings. Look into the next","circle before reaching the middle. Let the","car change sides, catch the new slide and","feed the power back in as it settles."},
    {"Follow the wave in second. Leave the blue","cones clear. Look beyond the next switch.","Time the throttle to carry momentum across,","catch quickly, then soften your hands."},
    {"Choose a U and approach along its straight.","Set your speed before you turn in. Catch the","slide and follow the yellow line. Look down","the exit and unwind as grip returns."}
};
static bool promptVisible=false,rightHeld=false,manualCursor=false;
static void park(void*);
static bool padDown(SDL_GameControllerButton key){
    if(!SDL_GetKeyboardFocus())return false;
    for(const auto& p:schoolPads)
        if(p.controller && SDL_GameControllerGetButton(p.controller,key))return true;
    return false;
}
static bool canOpen(){
    return (nearby>=0 || localPhase>=0) && !following && !schoolDonut::enabled &&
        !schoolDonut::lesson.note && !schoolEye::drill.active && !schoolLog.active();
}
// Keep a held D-pad direction from opening a card when the car comes to rest.
static bool refreshPrompt(void* screen){
    bool down=padDown(SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
    bool pressed=down && !rightHeld && promptVisible;
    rightHeld=down;
    bool visible=canOpen();
    int id=visible && localPhase<0?nearby:-1;
    bool focused=SDL_GetKeyboardFocus()!=nullptr;
    const auto* mouse=GfuiMouseInfo();
    int hover=mouse?grid.hit(mouse->X,mouse->Y):-1;
    unsigned keys=0;
    if(id>=0 && focused){
        const SDL_GameControllerButton buttons[]={SDL_CONTROLLER_BUTTON_DPAD_UP,
            SDL_CONTROLLER_BUTTON_DPAD_DOWN,SDL_CONTROLLER_BUTTON_DPAD_LEFT,
            SDL_CONTROLLER_BUTTON_DPAD_RIGHT,SDL_CONTROLLER_BUTTON_A};
        for(int i=0;i<5;i++)if(padDown(buttons[i]))keys|=1u<<i;
        if(SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_TAB])keys|=32;
        if(SDL_GetMouseState(nullptr,nullptr)&SDL_BUTTON_LMASK)keys|=64;
    }
    choice=grid.poll(focused?id:-1,keys,hover);
    if(visible!=promptVisible){
        promptVisible=visible;

        if(visible || manualCursor)GfuiMouseShow();else GfuiMouseHide();
    }
    GfuiVisibilitySet(screen,promptButton,visible && localPhase>=0?GFUI_VISIBLE:GFUI_INVISIBLE);
    return visible && (localPhase>=0?pressed:choice>=0);
}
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
    promptVisible=false;rightHeld=true;manualCursor=false;
    grid=Parking{};choice=-1;bayNavigation=baySelect=false;
    preview=approachingIntro=false;
    nearby=localPhase=-1;lastSpot=-2;stillSince=-1;
    clearPoints();
    following=pending;pending=moving=false;
}
static void updateStop(double now,const tCarElt& car){
    nearby=localPhase=-1;
    // A passive hint only. Do not open the station or consume an input.
    const double behind=car._pos_Y-sites[Intro].y;
    approachingIntro=!following && std::abs(car._pos_X-sites[Intro].x)<2.75 &&
        behind>5.1 && behind<11. && std::sin(car._yaw)<-.8;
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
static float strength[Stations]={};
static void prepareBeacons(const tCarElt& car){
    auto p=GfSchoolEyePoint();
    p[0].active=true;
    for(int i=0;i<Stations;i++){
        double x=sites[i].x,y=sites[i].y;
        double d=distance2D(x-car._pos_X,y-car._pos_Y);
        strength[i]=float(std::max(0.,std::min(1.,(d-10.)/24.)));
        p[beacon+2*i]={x,y,.12,0,0,true,false};
        p[beacon+2*i+1]={x,y,9.,0,0,true,false};
    }
}
static void drawBeacons(){
    auto p=GfSchoolEyePoint();
    glPushAttrib(GL_LIGHTING_BIT|GL_ENABLE_BIT);
    glDisable(GL_TEXTURE_2D);
    glShadeModel(GL_SMOOTH);
    glBegin(GL_QUADS);
    for(int i=0;i<Stations;i++){
        const auto& b=p[beacon+2*i];const auto& t=p[beacon+2*i+1];
        if(strength[i]<=0 || !b.visible || !t.visible)continue;
        float x=float(b.u*640),y=float(b.v*480),tx=float(t.u*640),ty=float(t.v*480);
        float w=std::max(2.f,std::min(21.f,(ty-y)*.22f));
        for(int side:{-1,1}){
            glColor4f(.12f,1,.83f,.31f*strength[i]);glVertex2f(x,y);
            glColor4f(.12f,1,.83f,0);glVertex2f(x+side*w,y);
            glVertex2f(tx+side*w*.70f,ty);glVertex2f(tx,ty);
        }
    }
    glEnd();glPopAttrib();
}
static void prepare(double now,const tCarElt& car){
    prepareBeacons(car);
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
    if(!approachingIntro && !GfSchoolEyePoint()[0].active && !following && nearby<0 && localPhase<0)return;
    if(schoolDonut::enabled || schoolDonut::lesson.note || schoolEye::drill.active)return;
    using schoolStudent::box;
    float bg[]={.022f,.028f,.04f,.94f},white[]={1,1,1,1},gold[]={1,.83f,.13f,1};
    float colors[][4]={{.13f,.69f,1,1},{0,1,1,1},{.23f,1,.4f,1},{1,.83f,.1f,1}};
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_COLOR_BUFFER_BIT|GL_LINE_BIT);
    glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
    glDisable(GL_DEPTH_TEST);glDisable(GL_LIGHTING);glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    auto line=[](int y,const char* s,float* color){GfuiDrawString(s,color,GFUI_FONT_SMALL_C,21,y);};
    if(!following)drawBeacons();
    if((preview || following) && clip.recorded)ghost();
    if(following){
        box(10,365,326,72,bg);
        line(416,"REPLAY   /   Recorded ghost",gold);
        line(395,moving?"Drive inside the ghost.":"Move off to start the ghost.",white);
        line(375,"Pause   /   End ghost",white);
    }else if(approachingIntro){
        box(10,393,346,40,bg);
        box(10,429,346,4,gold);
        line(405,"Drive forward and stop in the glowing box.",white);
    }else if(localPhase>=0){
        box(10,286,387,150,bg);box(10,432,387,4,colors[localPhase]);
        line(410,names[localPhase],colors[localPhase]);
        for(int i=0;i<4;i++)line(388-18*i,hints[localPhase][i],white);
    }else if(nearby>=0 && promptVisible && grid.site==nearby){
        const auto* mouse=GfuiMouseInfo();
        int hover=mouse?grid.hit(mouse->X,mouse->Y):-1;
        int base=Parking::bottom(grid.count()-1)-47;
        float teal[]={.06f,.27f,.28f,1},hot[]={.07f,.42f,.4f,1},off[]={.13f,.17f,.22f,1};
        box(10,base,387,436-base,bg);box(10,432,387,4,gold);
        GfuiDrawString(sites[nearby].name,gold,GFUI_FONT_BIG_C,20,400);
        auto description=[&](int row,const char* s){
            GfuiDrawString(s,white,GFUI_FONT_MEDIUM_C,21,379-19*row);
        };
        if(grid.detail==Parking::Guide){
            for(int n=0;n<4;n++)description(n,tips[nearby][n]);
        }else if(grid.detail==Parking::CoachHelp){
            std::string key="Coach   /   "+schoolEye::binding();
            GfuiDrawString(key.c_str(),gold,GFUI_FONT_MEDIUM_C,21,379);
            description(1,"Tap to record. Drive the exercise, then tap");
            description(2,"again to review. Try one change from the");
            description(3,"highlighted part. Tap a third time to clear.");
        }else{
            std::string guide=sites[nearby].guide;
            auto split=guide.find(". ");
            description(0,guide.substr(0,split+1).c_str());
            description(1,guide.substr(split+2).c_str());
        }
        const char* labels[]={"Instructor demo","Drift with a ghost","How to do this skill","Coaching tutorial","Open handbook","Eye Lead Time"};
        for(int n=0;n<grid.count();++n){
            int x=Parking::left(n),y=Parking::bottom(n);
            bool selected=n==grid.selected;
            box(x,y,181,27,hover==n||selected?hot:n<2?teal:off);
            if(selected||grid.detail==n)box(x,y,4,27,gold);
            GfuiDrawString(labels[n],n<2||selected?gold:white,GFUI_FONT_SMALL_C,x+10,y+7);
        }
        line(base+26,"D-pad then A   /   Tab then Enter   /   Click",white);
        line(base+7,"Drive away to close",gold);
        if(mouse && hover>=0){
            box(mouse->X-5,mouse->Y-1,11,3,bg);box(mouse->X-1,mouse->Y-5,3,11,bg);
            box(mouse->X-4,mouse->Y,9,1,white);box(mouse->X,mouse->Y-4,1,9,white);
        }
    }
    // GFUI paints its software pointer before this HUD. Keep it visible
    // over the in-card target. The native button handles mouse release.
    if(promptVisible && localPhase>=0){
        const auto* m=GfuiMouseInfo();
        bool hover=m && m->X>=18 && m->X<=388 && m->Y>=294 && m->Y<=319;
        float teal[]={.08f,.31f,.31f,1},hot[]={.10f,.43f,.41f,1};
        box(18,293,370,29,hover?hot:teal);box(18,293,4,29,gold);
        GfuiDrawString("Instructor",gold,GFUI_FONT_MEDIUM_C,30,298);
        GfuiDrawString("D-pad Right  /  Enter",white,GFUI_FONT_SMALL_C,186,301);
        if(m && m->X>=10 && m->X<=397 && m->Y>=286 && m->Y<=436){
            box(m->X-5,m->Y-1,11,3,bg);box(m->X-1,m->Y-5,3,11,bg);
            box(m->X-4,m->Y,9,1,white);box(m->X,m->Y-4,1,9,white);
        }
    }
    glPopMatrix();glPopAttrib();
}
}
