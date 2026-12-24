#pragma once
#include <algorithm>
#include <cmath>
#include <string>

// This drill only observes the car. It never constructs a scored lesson.
namespace schoolEye {
constexpr double pi=3.141592653589793;
// The legacy Windows portability header remaps hypot in the game build.
inline double length2D(double x,double y) {return std::sqrt(x*x+y*y);}
struct Arc {
    int gear=0, side=0, turn=0;
    double radius=0, cx=0, bearing=0, carX=0, carY=0;
    bool valid=false;
    // Follow the paint through the shared tangent onto the opposite lobe.
    void ahead(double distance,double& x,double& y)const {
        double a=bearing, center=cx, delta=distance/radius;
        int direction=turn;
        if(side) {
            const double gate=side<0?0:pi;
            const double left=std::fmod(direction*(gate-a)+4*pi,2*pi);
            if(left<delta) {
                center=835-side*radius;
                a=gate+pi;
                direction=-direction;
                delta-=left;
            }
        }
        x=center+radius*std::cos(a+direction*delta);
        y=200+radius*std::sin(a+direction*delta);
    }
};

inline Arc recognize(double x,double y,double vx,double vy,int gear) {
    Arc best;
    if(gear<1 || gear>3) return best;
    double r=12.5*(1<<(gear-1)), speed=length2D(vx,vy), error=1e6;
    for(int side=-1;side<=1;++side) {
        if(side && (x-835)*side<0) continue;
        double cx=side?835+side*r:675;
        double dx=x-cx, dy=y-200, radius=length2D(dx,dy);
        double diff=std::abs(radius-r);
        if(diff>r*.24 || diff>=error || radius<1 || speed<2) continue;
        double tangent=(dx*vy-dy*vx)/(radius*speed);
        if(std::abs(tangent)<.72) continue;
        best.carX=x; best.carY=y;
        best.gear=gear; best.side=side; best.radius=r; best.cx=cx;
        best.turn=tangent>0?1:-1;
        best.bearing=std::atan2(dy,dx);
        best.valid=true;
        error=diff;
    }
    return best;
}

struct Drill {
    bool active=false, quiz=false, showing=false, locked=false;
    int level=0, index=0, answer=0;
    double last=-1, stable=0, lost=0, remaining=0, visible=0, wait=0;
    double x=0,y=0;
    Arc route;
    std::string message;
    double messageUntil=-1;
    const char* choice(int n)const {
        static const char* words[3][4]={{"ANGLE","ANKLE","AMPLE","APPLE"},
            {"SHIFT","SWIFT","SHAFT","SHIRT"},{"SLIDE","GLIDE","SLICE","SLATE"}};
        return words[level][(n-answer+4)%4];
    }
    char letter()const {return choice(answer)[index];}
    double nearLimit()const {return 4.+level*2.;}
    double farLimit()const {return 11.+level*3.;}
    void restart(double now,const char* reason) {
        showing=locked=quiz=false;
        index=0;
        route=Arc{};
        lost=stable=visible=0;
        wait=.35;
        message=reason;
        messageUntil=now+1.7;
    }
    void begin(int completed,unsigned seed) {
        *this=Drill{};
        level=completed>=3?0:completed;
        answer=int(seed%4);
        active=true;
    }
    // Advance only while a real, visible letter is travelling toward the car.
    void sample(double now,const Arc& arc,double speed,double slip,double yawRate,
                bool onScreen) {
        if(!active || quiz) return;
        double dt=last<0?0:std::max(0.,now-last);
        if(now<last) restart(now,"Reset - drive restarted");
        last=now;
        if(speed>=2 && std::abs(slip)>1.35 && std::abs(yawRate)>.5) {
            if(locked || index || stable>0) restart(now,"Reset - spin");
            return;
        }
        const bool drifting=arc.valid && std::abs(slip)>=.16 && std::abs(slip)<=1.2;
        const bool same=route.gear==arc.gear && (!!route.side==!!arc.side)
            && (route.side==arc.side?route.turn==arc.turn:route.turn==-arc.turn);
        if(!drifting || (locked && !same)) {
            if(!locked) {stable=0;return;}
            lost+=dt;
            if(lost>1.) restart(now,"Reset - slide or painted line lost");
            // A brief change of side through grip keeps the word in progress.
            else if(showing) { showing=false; wait=.15; }
            return;
        }
        lost=0;
        if(!locked) {
            stable=same?stable+dt:0;
            route=arc;
            if(stable<.65) return;
            locked=true;
        }
        route=arc;
        if(!showing) {
            wait-=dt;
            if(wait>0) return;
            remaining=farLimit();
            arc.ahead(remaining,x,y);
            showing=true;
            visible=0;
            return;
        }
        if(onScreen) visible+=dt;
        remaining-=speed*dt;
        if(remaining<=nearLimit() || length2D(x-arc.carX,y-arc.carY)<nearLimit()) {
            showing=false;
            wait=.38;
            if(visible>=.15) {
                ++index;
                if(index==5) quiz=true;
            } else {
                message="Letter out of view - try the chase camera";
                messageUntil=now+1.2;
            }
        }
    }
};
}
