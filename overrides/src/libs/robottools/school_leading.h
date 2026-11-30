#pragma once
#include "school_steering.h"
#include "../../interfaces/school_linkage.h"
namespace school {
struct RoadContact { double vx=0,vy=0,load=0,toe=0; bool valid=false; };
struct LeadingInput {
    RoadContact right,left;
    double wheelbase=2.6,track=-1.6,lock=.7853981634;
    double ackermannGap=-1; // original linkage unless explicitly configured
    double input=0,inRate=3.141592654,outRate=6.283185307;
    double gain=1,responseMs=60,authority=1;
    double bodySlip=0,forwardSpeed=0,trimDegrees=5; // radians, m/s, degrees
    bool analog=false;
};
struct LeadingDiagnostic {double road=0,target=0,leftShare=.5,contact=0,player=0,blend=0,trim=0;int leader=-1;};
inline double inverseWheel(double heading,int wheel,const LeadingInput& in) {
    double lo=-in.lock,hi=in.lock;
    for(int k=0;k<32;++k){double mid=.5*(lo+hi);if(linkedWheel(mid,wheel,in.wheelbase,in.track,in.lock,in.ackermannGap)<heading)lo=mid;else hi=mid;}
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
    double total=w[0]+w[1],road=0,engagement=0,center=0;
    if(total>0){
        d.leftShare=w[1]/total;d.leader=std::fabs(side)<.25?-1:(side>0?1:0);
        road=0;
        for(int i=0;i<2;++i)if(w[i]>0){
            const double speed=std::sqrt(c[i].vx*c[i].vx+c[i].vy*c[i].vy);
            const double moving=clamp((speed-.5)/2.5,0,1);
            // Forward-facing direction stays continuous through sideways travel.
            // Beyond sideways, fade to neutral instead of choosing the opposite
            // rolling-line branch. Reverse caster is deliberately NOT simulated.
            const double longitudinal=speed>.01?c[i].vx/speed:1;
            double forward=clamp(1+longitudinal/.35,0,1);
            forward=forward*forward*(3-2*forward);
            const double direction=std::atan2(c[i].vy,c[i].vx);
            const double share=w[i]/total;
            const double gripLoad=c[i].load/(c[i].load+1000);
            const double follow=moving*forward*gripLoad;
            road+=share*follow*inverseWheel(direction-c[i].toe,i,in);
            engagement+=share*follow;
            center+=share*((1-moving)+moving*(1-forward));
        }
    }
    if(engagement>0)road/=engagement;
    d.road=road;d.contact=engagement;
    // Continuous dead-zone remap: crossing 2% never replaces a road target.
    const double raw=clamp(in.input,-1,1);
    const double u=std::fabs(raw)<=.02?0:std::copysign((std::fabs(raw)-.02)/.98,raw);
    // Experimental continuous-donut control, NOT a physical caster model.
    // Body slip only selects the control mode; local contacts still set road aim.
    const double rad=3.14159265358979323846/180;
    double slipBlend=clamp((std::fabs(in.bodySlip)/rad-8)/12,0,1);
    slipBlend=slipBlend*slipBlend*(3-2*slipBlend);
    double speedBlend=clamp((in.forwardSpeed-3)/3,0,1);
    speedBlend=speedBlend*speedBlend*(3-2*speedBlend);
    const double desiredBlend=engagement>0&&in.gain>0?slipBlend*speedBlend:0;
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
        // Separate driver rates from alignment. Both act on ONE bounded angle.
        // Driver IN/OUT applies only to the driver's contribution, not road catch.
        const double driverTarget=influence*authority*in.lock;
        const double driverLimit=(s.angle*(driverTarget-s.angle)<0?in.outRate:in.inRate)*h;
        const double driverMove=clamp(driverTarget-s.angle,-driverLimit,driverLimit);
        const double tau=in.responseMs*.001;
        const double centering=center+engagement*clamp(1-in.gain,0,1);
        const double autoStrength=roadStrength+centering;
        const double response=autoStrength<=0 ? 0 : (tau>0 ? 1-std::exp(-h*autoStrength/tau) : 1.0);
        const double autoTarget=autoStrength>0?(road*roadStrength+centering*driverTarget)/autoStrength:s.angle;
        double autoMove=(autoTarget-s.angle)*response;
        // Explicit alignment safety ceiling; independent of driver IN/OUT.
        const double autoLimit=12.5663706144*h; // 720 road-wheel degrees/s
        autoMove=clamp(autoMove,-autoLimit,autoLimit);
        double move=(1-player)*autoMove+player*driverMove;
        double target=(1-player)*autoTarget+player*driverTarget;
        // Separate rate-limited player offset; never mix in an absolute lock
        // target once fully engaged. Full stick means at most +/- trimDegrees.
        const double desiredTrim=u*authority*clamp(in.trimDegrees,0,15)*rad;
        const double trimLimit=(s.trim*(desiredTrim-s.trim)<0?in.outRate:in.inRate)*h;
        s.trim+=clamp(desiredTrim-s.trim,-trimLimit,trimLimit);
        s.driftBlend+=(desiredBlend-s.driftBlend)*(1-std::exp(-h/.12));
        const double trimTarget=clamp((autoStrength>0?road*roadStrength/autoStrength:s.angle)+s.trim,-in.lock,in.lock);
        const double trimMove=clamp((trimTarget-s.angle)*response,-autoLimit,autoLimit);
        move=(1-s.driftBlend)*move+s.driftBlend*trimMove;
        target=(1-s.driftBlend)*target+s.driftBlend*trimTarget;
        s.angle=clamp(s.angle+move,-in.lock,in.lock);s.rate=move/h;
        d.target=target;d.player=player;d.blend=s.driftBlend;d.trim=s.trim;
    }
    s.handActive=std::fabs(u)>0;return d;
}
}


