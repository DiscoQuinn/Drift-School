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

// Keep the result visible until acknowledged. Persisted badge progress
// can exceed the current level when the player is replaying the drill.
struct Result {
    bool correct=false;
    int next=0;
    std::string title, detail, progressText, action;
    void resolve(int level,bool right,int saved,bool stored,const std::string& pick,const std::string& word){
        correct=right;
        next=level+(right && stored?1:0);
        title=right?"Correct!":"Not quite";
        detail=right?"You read "+word+".":"You chose "+pick+". The word was "+word+".";
        action=next==3?"Free drive":right && stored?"Start level "+std::to_string(next+1):"Retry level "+std::to_string(next+1);
        if(right && !stored)progressText="Progress could not be saved. Retry this level.";
        else if(saved>=3)progressText="Gold badge already earned.";
        else if(next==3)progressText="All three levels complete! Gold badge earned.";
        else if(right)progressText=next==1?"2 more levels to earn your gold badge.":"1 more level to earn your gold badge.";
        else progressText="Try looking further ahead of the car.";
    }
};

struct Drill {
    bool active=false, quiz=false, showing=false, locked=false;
    int level=0, index=0, answer=0;
    double last=-1, stable=0, lost=0, remaining=0, visible=0, arcSinceLetter=0;
    bool first=true;
    double quizAt=-1;
    bool finalLetter()const {return showing && index==4;}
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
    double farLimit()const {return level==0?11.:level==1?16.8:23.8;}
    double interval()const {return level==0?pi:level==1?2*pi:4*pi;}
    // Compare signed angles, not elapsed seconds or pedal position. On a
    // crossover, measure the end of one lobe and the start of the next.
    static double sweep(const Arc& a,const Arc& b) {
        if(a.side==b.side) return a.turn*std::remainder(b.bearing-a.bearing,2*pi);
        double end=a.side<0?0:pi, start=b.side<0?0:pi;
        return a.turn*std::remainder(end-a.bearing,2*pi)
             + b.turn*std::remainder(b.bearing-start,2*pi);
    }
    void restart(double now,const char* reason) {
        showing=locked=quiz=false;
        quizAt=-1;
        index=0;
        route=Arc{};
        lost=stable=visible=0;
        first=true;
        arcSinceLetter=0;
        message=reason;
        messageUntil=now+1.7;
    }
    void begin(int completed,unsigned seed) {
        *this=Drill{};
        level=completed>=3?0:completed;
        answer=int(seed%4);
        active=true;
    }
    void finishLetter(double now) {
        showing=false;
        if(visible>=.15) {
            ++index;
            // The last marker fades several metres before the driver reaches it.
            if(index==5 && remaining<=0)quizAt=now+1.;
        } else {
            message="Letter out of view - try the chase camera";
            messageUntil=now+1.2;
        }
    }
    void passFinal(double now,double distance) {
        remaining-=distance;
        if(remaining<=0)quizAt=now+1.;
    }
    void sample(double now,const Arc& arc,double speed,double slip,double yawRate,
                bool onScreen) {
        if(!active || quiz) return;
        double dt=last<0?0:std::max(0.,now-last);
        if(now<last) restart(now,"Reset - drive restarted");
        last=now;
        // The full word is safe once passed. Use simulation time so pause
        // does not consume the final second or interrupt a successful run.
        if(quizAt>=0){quiz=now>=quizAt;return;}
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
            else if(index==5) passFinal(now,speed*dt);
            else if(showing) {
                if(onScreen) visible+=dt;
                remaining-=speed*dt;
                if(remaining<=nearLimit()) finishLetter(now);
            }
            return;
        }
        const double gap=lost;
        lost=0;
        if(!locked) {
            stable=same?stable+dt:0;
            route=arc;
            if(stable<.65) return;
            locked=true;
        } else {
            const double delta=sweep(route,arc);
            // Reject teleports, but bridge a brief grip interval at the gate.
            if(std::abs(delta)<=.12+2*speed*(dt+gap)/arc.radius)
                arcSinceLetter=std::max(0.,arcSinceLetter+delta);
        }
        route=arc;
        if(index==5){passFinal(now,speed*dt);return;}
        if(!showing) {
            if(!first && arcSinceLetter+1e-8<interval()) return;
            first=false;
            arcSinceLetter=0;
            remaining=farLimit();
            arc.ahead(remaining,x,y);
            showing=true;
            visible=0;
            return;
        }
        if(onScreen) visible+=dt;
        remaining-=speed*dt;
        if(remaining<=nearLimit() || length2D(x-arc.carX,y-arc.carY)<nearLimit())
            finishLetter(now);
    }
};
}
