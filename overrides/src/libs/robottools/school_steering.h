#pragma once
#include <algorithm>
#include <cmath>
namespace school {
inline double clamp(double v,double a,double b){return std::max(a,std::min(b,v));}
struct SteeringState {double angle=0,rate=0,handTarget=0,driftBlend=0,trim=0;bool handActive=false;double continuousRoad=0,continuousOffset=0;int controlMode=-1;};
struct SteeringInput {
 double input=0,roadTorque=0,lock=.7853981634;
 double inRate=3.1415926536,outRate=6.2831853072;
 double inertia=12,damping=180,roadGain=1,authority=1;
 bool analog=false;
};
struct SteeringDiagnostic {double road=0,hand=0,target=0,rate=0;};
// Torque-driven, reduced steering-column model. No chassis-yaw correction.
inline SteeringDiagnostic step(SteeringState& s,const SteeringInput& in,double dt){
 SteeringDiagnostic d;
 if(!(dt>0)||dt>.25||!std::isfinite(dt)||!std::isfinite(in.roadTorque)||!std::isfinite(in.input))return d;
 const double inertia=std::max(.1,in.inertia), damping=std::max(0.0,in.damping);
 const int n=static_cast<int>(std::ceil(std::min(dt,.25)/.001));
 const double h=std::min(dt,.25)/std::max(1,n);
 const double u=clamp(in.input,-1,1),lock=std::max(.01,in.lock);
 const bool active=std::fabs(u)>.02;
 if(active&&!s.handActive)s.handTarget=s.angle;
 for(int k=0;k<n;++k){
  if(active){
   if(in.analog) s.handTarget=u*lock;
   else {
    double rate=s.handTarget*u<0?in.outRate:in.inRate;
    double next=s.handTarget+u*rate*h;
    if(next*s.handTarget<0)next=0;
    s.handTarget=clamp(next,-lock,lock);
   }
  } else s.handTarget=s.angle;
  const double road=in.roadTorque*in.roadGain;
  const double hand=active?clamp(1800*(s.handTarget-s.angle)-90*s.rate,-600,600)*in.authority:0;
  // Implicit damping avoids explicit-Euler damping instability.
  s.rate=(s.rate+h*(road+hand)/inertia)/(1+h*damping/inertia);
  // One total steering rate, including BOTH road and driver influences.
  const double maxRate=s.angle*s.rate<0?in.outRate:in.inRate;
  s.rate=clamp(s.rate,-maxRate,maxRate);
  double next=s.angle+s.rate*h;
  s.angle=clamp(next,-lock,lock);
  if(s.angle!=next)s.rate=0;
  d.road=road;d.hand=hand;d.target=s.handTarget;d.rate=s.rate;
 }
 s.handActive=active;return d;
}
}

using SchoolSteeringState=school::SteeringState;
