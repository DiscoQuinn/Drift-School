#pragma once
#include "school_steering.h"
namespace school {
struct RoadContact { double vx=0,vy=0,load=0,toe=0; bool valid=false; };
struct LeadingInput {
    RoadContact right,left;
    double wheelbase=2.6,track=-1.6,lock=.7853981634;
    double input=0,inRate=3.141592654,outRate=6.283185307;
    double gain=1,responseMs=180,authority=1;
    bool analog=false;
};
struct LeadingDiagnostic {double road=0,target=0,leftShare=.5,contact=0,player=0;int leader=-1;};
inline double linkedWheel(double angle,int wheel,double base,double track) {
    const double other=std::atan2(base*std::fabs(std::tan(angle)),base-std::fabs(std::tan(angle))*track);
    return angle>0 ? (wheel==0?other:angle) : (wheel==0?angle:-other);
}
inline double inverseWheel(double heading,int wheel,const LeadingInput& in) {
    double lo=-in.lock,hi=in.lock;
    for(int k=0;k<32;++k){double mid=.5*(lo+hi);if(linkedWheel(mid,wheel,in.wheelbase,in.track)<heading)lo=mid;else hi=mid;}
    return .5*(lo+hi);
}
// KINEMATIC road-direction aid, not caster torque dynamics. Load modifies
// selection/response; it does not establish physical aligning moment or grip.
inline LeadingDiagnostic stepLeading(SteeringState& s,const LeadingInput& in,double dt) {
    LeadingDiagnostic d;d.road=s.angle;d.target=s.angle;d.leftShare=-1;
    if(!(dt>0)||dt>.25||!std::isfinite(dt))return d;
    RoadContact c[2]={in.right,in.left};double valid[2]={0,0};
    for(int i=0;i<2;++i)valid[i]=c[i].valid&&std::isfinite(c[i].vx)&&std::isfinite(c[i].vy)&&std::isfinite(c[i].load)&&c[i].load>20 ? 1:0;
    for(int i=0;i<2;++i)if(!valid[i])c[i]=RoadContact{};
    double side=0,count=valid[0]+valid[1];
    if(count>0)side=(valid[0]*c[0].vy+valid[1]*c[1].vy)/count;
    // Smooth preference: .5 at straight travel, up to .95 for the leader.
    // A .05 floor lets the loaded trailing tire take over before lift-off.
    const double prefLeft=.5+.45*std::tanh(side/.5);
    double w[2]={valid[0]*(1-prefLeft)*c[0].load,valid[1]*prefLeft*c[1].load};
    if(w[0]+w[1]<1e-6){w[0]=valid[0]*c[0].load;w[1]=valid[1]*c[1].load;}
    double total=w[0]+w[1],road=s.angle,engagement=0;
    if(total>0){
        d.leftShare=w[1]/total;d.leader=std::fabs(side)<.25?-1:(side>0?1:0);
        road=0;
        for(int i=0;i<2;++i)if(w[i]>0){
            // Fold reverse travel to the same rolling LINE (no 180-degree jump).
            double direction=std::atan2(c[i].vy,c[i].vx);
            if(direction>1.5707963268)direction-=3.1415926536;
            if(direction<-1.5707963268)direction+=3.1415926536;
            road+=(w[i]/total)*inverseWheel(direction-c[i].toe,i,in);
            const double speed=std::sqrt(c[i].vx*c[i].vx+c[i].vy*c[i].vy);
            engagement+=(w[i]/total)*clamp((speed-.5)/2.5,0,1)*c[i].load/(c[i].load+1000);
        }
    }
    d.road=road;d.contact=engagement;
    // Continuous dead-zone remap: crossing 2% never replaces a road target.
    const double raw=clamp(in.input,-1,1);
    const double u=std::fabs(raw)<=.02?0:std::copysign((std::fabs(raw)-.02)/.98,raw);
    const int n=std::max(1,static_cast<int>(std::ceil(dt/.001)));const double h=dt/n;
    for(int k=0;k<n;++k){
        double influence=u;
        if(!in.analog){
            if(u!=0){
                const double rate=s.handTarget*u<0?in.outRate:in.inRate;
                s.handTarget=clamp(s.handTarget+u*rate*h,-in.lock,in.lock);
            }else{
                double step=in.outRate*h;
                s.handTarget=std::fabs(s.handTarget)<=step?0:s.handTarget-std::copysign(step,s.handTarget);
            }
            influence=s.handTarget/in.lock;
        }
        const double authority=clamp(in.authority,0,1);
        const double player=std::fabs(influence)*authority;
        const double roadStrength=engagement*std::max(0.0,in.gain);
        // Input biases the road direction progressively toward the selected lock.
        // Full stick reaches lock; released hands retain the unmodified road target.
        // No-contact driver input is absolute, not an integrator that runs to lock.
        const double base=roadStrength>0?road:0;
        double target=base*(1-player)+influence*authority*in.lock;
        double strength=roadStrength*(1-player)+player;
        if(strength<=0)target=s.angle;
        const double tau=std::max(.02,in.responseMs*.001);
        double move=(target-s.angle)*(1-std::exp(-h*strength/tau));
        // Split at center so separate inward/outward limits remain meaningful.
        if(s.angle*(s.angle+move)<0)move=-s.angle;
        double limit=(s.angle*move<0?in.outRate:in.inRate)*h;
        move=clamp(move,-limit,limit);
        s.angle=clamp(s.angle+move,-in.lock,in.lock);s.rate=move/h;
        d.target=target;d.player=player;
    }
    s.handActive=std::fabs(u)>0;return d;
}
}
