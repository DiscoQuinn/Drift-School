#pragma once
#include <algorithm>
#include <cmath>

namespace schoolDrift {
struct Feedback {
    double lastTime=-1, score=0, driftTime=0, neutralSince=-1, noticeUntil=-1;
    double previousSpeed=0, previousAngle=0, edgeTime=0;
    int side=0, tier=0, notice=0, links=0;
    bool active=false, transition=false;
};
static Feedback state;
static const char* names[]={"","Cool Drift!","Awesome Drift!","Amazing Drift!","Perfect Drift!"};

static void emit(int tier,double time,const tCarElt& car,const char* reason)
{
    state.notice=tier;
    state.noticeUntil=time+1.7;
    if(!schoolLog.active())return;
    char event[192];
    snprintf(event,sizeof(event),"# drift_feedback sim_s=%.3f x_m=%.3f y_m=%.3f tier=%d reason=%s",
             time,car._pos_X,car._pos_Y,tier,reason);
    schoolLog.note(event);
}

static double bound(double value,double lo,double hi)
{
    return std::max(lo,std::min(hi,value));
}

static void update(const tCarElt& car,double time)
{
    if(!std::isfinite(time))return;
    const double speed=SchoolPlanSpeed(car._speed_x,car._speed_y);
    const double angle=std::atan2(car._speed_y,car._speed_x)*180/3.141592653589793;
    if(!std::isfinite(speed)||!std::isfinite(angle))return;
    if(state.lastTime<0 || time<state.lastTime){
        state=Feedback{};
        state.lastTime=time;
        state.previousSpeed=speed;
        state.previousAngle=angle;
        return;
    }
    const double elapsed=time-state.lastTime;
    if(elapsed<=0)return;
    const double dt=std::min(elapsed,.1);
    state.lastTime=time;
    const double oldSpeed=state.previousSpeed, oldAngle=state.previousAngle;
    state.previousSpeed=speed;
    state.previousAngle=angle;
    const double magnitude=std::abs(angle);
    const int direction=angle<0?-1:1;
    const bool sliding=speed>7 && magnitude>=11 && magnitude<68;
    const bool lostControl=speed<4 || magnitude>82;
    if(state.active && (!sliding || direction!=state.side) && state.neutralSince<0)
        state.neutralSince=time;
    if(state.active && state.neutralSince>=0 && magnitude<11){
        // A deliberate yaw reversal may pass through zero angle without ending the combo.
        if(std::abs(car._yaw_rate)>.34 && std::abs(car._steerCmd)>.12 &&
           (angle-oldAngle)*state.side<0)
            state.transition=true;
    }
    if(state.active && (lostControl || (state.neutralSince>=0 &&
       time-state.neutralSince>(state.transition?.65:.22)))){
        if(!lostControl && state.score>=92 && state.driftTime>=4 && state.links>0 &&
           speed>=10 && magnitude<12)
            emit(4,time,car,"linked_combo_finished");
        state.active=false;
        state.tier=0;
        state.neutralSince=-1;
        state.transition=false;
    }
    if(!state.active && sliding){
        state.active=true;
        state.score=0;
        state.driftTime=0;
        state.edgeTime=0;
        state.links=0;
        state.side=direction;
    }
    if(!state.active){
        state.score=std::max(0.0,state.score-48*dt);
        return;
    }
    if(!sliding)return;
    if(direction!=state.side){
        if(!state.transition && (angle-oldAngle)*state.side>=0)return;
        ++state.links;
        state.side=direction;
        state.score=std::min(100.0,state.score+10);
    }
    state.neutralSince=-1;
    state.transition=false;
    state.driftTime+=dt;
    const double speedQuality=bound((speed-7)/17,0.0,1.0);
    const double angleQuality=bound((magnitude-10)/24,0.0,1.0);
    const double deceleration=std::max(0.0,(oldSpeed-speed)/dt);
    const double flowLoss=std::max(0.0,deceleration-5);
    const double edge=std::min(double(car._trkPos.toLeft),double(car._trkPos.toRight));
    const bool controlledEdge=car._trkPos.seg && edge>=0 && edge<1.9 &&
                              magnitude>=16 && deceleration<7;
    if(controlledEdge)state.edgeTime+=dt;
    const double edgeBonus=controlledEdge?8.0:0.0;
    state.score=bound(state.score+dt*(8+13*speedQuality+12*angleQuality+edgeBonus-4*flowLoss),0.0,100.0);
    const int tier=state.score>=76 && state.driftTime>=2?3:
                   state.score>=43 && state.driftTime>=1.1?2:
                   state.score>=17 && state.driftTime>=.45?1:0;
    if(tier>state.tier && time>=state.noticeUntil-.75){
        state.tier=tier;
        emit(tier,time,car,tier==1?"controlled_slide":tier==2?"sustained_speed_angle":
             state.links?"linked_flow":state.edgeTime>.5?"controlled_edge_line":"sustained_flow");
    }
}

static void draw()
{
    if(state.score<1 && state.lastTime>=state.noticeUntil)return;
    constexpr float x=419,y=141,width=211;
    float plate[]={.04f,.06f,.08f,.94f}, fill[]={1.f,.66f,.17f,1.f}, text[]={.95f,.95f,1.f,1.f};
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
    glDisable(GL_TEXTURE_2D);glDisable(GL_DEPTH_TEST);glDisable(GL_LIGHTING);glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glColor4fv(plate);
    glBegin(GL_QUADS);glVertex2f(x,y);glVertex2f(x+width,y);glVertex2f(x+width,y+8);glVertex2f(x,y+8);glEnd();
    glColor4fv(fill);
    const float end=x+width*static_cast<float>(state.score/100);
    glBegin(GL_QUADS);glVertex2f(x,y);glVertex2f(end,y);glVertex2f(end,y+8);glVertex2f(x,y+8);glEnd();
    GfuiDrawString(state.lastTime<state.noticeUntil?names[state.notice]:"Excitement",text,GFUI_FONT_SMALL_C,x,y+12);
    glPopMatrix();glPopAttrib();
}
}
