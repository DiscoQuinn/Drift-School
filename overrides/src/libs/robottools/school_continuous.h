#pragma once
#include "school_leading.h"
namespace school {
// Controller aid, not physical caster. No body-slip mode, no yaw feedback,
// no input-dependent authority blend. The player always requests an offset
// of input * lock; a separate filtered road reference is added and then clipped.
struct ContinuousDiagnostic {
 double road=0,baseline=0,request=0,offset=0,target=0,unclipped=0,clip=0;
 double leftShare=-1,rate=0;bool valid=false,driverLimited=false;
};
inline double continuousAxis(double input){
 const double v=clamp(input,-1,1);
 return std::fabs(v)<=.02?0:std::copysign((std::fabs(v)-.02)/.98,v);
}
inline ContinuousDiagnostic stepContinuous(SteeringState& s,const LeadingInput& in,double dt,bool direct=false){
 ContinuousDiagnostic d;
 if(!(dt>0)||dt>.25||!std::isfinite(dt)||!std::isfinite(in.input))return d;
 const double lock=std::max(.01,in.lock),u=continuousAxis(in.input);
 const RoadContact contacts[]={in.right,in.left};double weight[2]={0,0},desiredRoad=0;
 if(!direct)for(int i=0;i<2;++i){const auto& c=contacts[i];
  if(!c.valid||!std::isfinite(c.load)||c.load<=20||!std::isfinite(c.vx)||!std::isfinite(c.vy))continue;
  const double speed=std::sqrt(c.vx*c.vx+c.vy*c.vy);
  // Smooth low-speed/reverse fade affects only the road reference, never
  // the meaning or range of player input. No leading-wheel preference.
  const double moving=clamp((speed-.5)/2.5,0,1);
  const double forward=speed>.01?clamp(c.vx/speed/.35,0,1):0;
  weight[i]=c.load*moving*forward;
 }
 const double total=weight[0]+weight[1];
 if(total>0){
  d.valid=true;d.leftShare=weight[1]/total;
  for(int i=0;i<2;++i)if(weight[i]>0)desiredRoad+=weight[i]/total*inverseWheel(std::atan2(contacts[i].vy,contacts[i].vx)-contacts[i].toe,i,in);
 }
 d.road=desiredRoad;d.request=u*clamp(in.authority,0,1)*lock;
 const double gain=direct?0:clamp(in.gain,0,4);
 desiredRoad=clamp(desiredRoad*gain,-lock,lock);
 const int n=std::max(1,static_cast<int>(std::ceil(dt/.001)));const double h=dt/n;
 for(int k=0;k<n;++k){
  const double old=s.continuousOffset;
  const double driverRate=(old*(d.request-old)<0?in.outRate:in.inRate);
  const double move=clamp(d.request-old,-std::max(0.0,driverRate)*h,std::max(0.0,driverRate)*h);
  s.continuousOffset=clamp(old+move,-lock,lock);
  d.driverLimited=d.driverLimited||std::fabs(d.request-old)>std::max(0.0,driverRate)*h+1e-12;
  const double roadChange=(desiredRoad-s.continuousRoad)*((in.responseMs>0 ? 1-std::exp(-h/(in.responseMs*.001)) : 1.0));
  s.continuousRoad+=clamp(roadChange,-12.5663706144*h,12.5663706144*h);
  d.unclipped=s.continuousRoad+s.continuousOffset;
  d.target=clamp(d.unclipped,-lock,lock);d.clip=d.unclipped-d.target;
  const double outputMove=clamp(d.target-s.angle,-12.5663706144*h,12.5663706144*h);
  s.angle=clamp(s.angle+outputMove,-lock,lock);s.rate=outputMove/h;
 }
 s.driftBlend=0;s.trim=s.continuousOffset;
 d.baseline=s.continuousRoad;d.offset=s.continuousOffset;d.rate=s.rate;return d;
}
}
