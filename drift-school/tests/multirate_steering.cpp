#include "../../overrides/src/libs/robottools/school_steering.h"
#include <cassert>
#include <cstdio>
struct Result {double vy,r,angle,maxAngle,maxRate,tailMotion;};
// Independent four-contact surrogate with a Speed Dreams-shaped Magic Formula.
// Physics 500Hz, sampled road moment / steering 50Hz (or varied test rate).
Result run(double vx,double mu,double sign,double driverDt,int scenario){
 const double m=1500,iz=2500,a=1.3,b=1.35,track=-1.55,h=.002;
 double vy=4*sign,r=.25*sign,maxa=0,maxr=0,tail=0,nextDriver=0;
 school::SteeringState steering;school::SteeringInput input;
 double previous=0;
 for(int k=0;k<5000;++k){
  double t=k*h,fxTotal=0,fyTotal=0,yawMoment=0,roadMoment=0;
  const double q=steering.angle;
  const double other=std::atan2((a+b)*std::fabs(std::tan(q)),(a+b)-std::fabs(std::tan(q))*track);
  for(int wheel=0;wheel<4;++wheel){
   bool front=wheel<2;double x=front?a:-b,y=(wheel%2)?-track*.5:track*.5;
   double delta=front?((q>0)?(wheel==0?other:q):(wheel==0?q:-other)):0;
   double cvx=vx-r*y,cvy=vy+r*x;
   double slip=std::atan2(std::sin(std::atan2(cvy,cvx)-delta),std::cos(std::atan2(cvy,cvx)-delta));
   double fz=m*9.81*(front?b:a)/(a+b)*.5;
   bool contact=!(scenario==2 && front && t>1 && t<1.5);
   double effectiveMu=mu*((scenario==1&&!front&&t<2)? .35:1);
   double sy=std::sin(slip),s=std::fabs(sy),B=12,C=1.8,E=.7;
   double z=B*s;
   double F=std::sin(C*std::atan(z*(1-E)+E*std::atan(z)))*fz*effectiveMu;
   double fn=(s>1e-8&&contact)?-F*sy/s:0;
   double fx=-fn*std::sin(delta),fy=fn*std::cos(delta);
   fxTotal+=fx;fyTotal+=fy;yawMoment+=x*fy-y*fx;
   if(front&&contact){
    double mz=.025*fz*effectiveMu*std::sin(2*std::atan(slip/.06));
    roadMoment+=-.04*fn+mz;
   }
  }
  if(t+1e-8>=nextDriver){
   input.roadTorque=school::clamp(roadMoment,-1000,1000)*school::clamp((std::sqrt(vx*vx+vy*vy)-.5)/2.5,0,1);
   input.input=0;
   if(scenario==3){input.analog=true;if(t>1&&t<1.8)input.input=-.3*sign;}
   if(scenario==4){input.analog=false;if(t>1&&t<1.15)input.input=-sign;}
   school::step(steering,input,driverDt);nextDriver+=driverDt;
  }
  double dr=yawMoment/iz;
  // Exact body-frame rotation split avoids a constant-forward-speed servo
  // injecting energy into a large-angle spin.
  double rotation=-r*h,cs=std::cos(rotation),sn=std::sin(rotation);
  double nvx=(vx+h*fxTotal/m)*cs-(vy+h*fyTotal/m)*sn;
  double nvy=(vx+h*fxTotal/m)*sn+(vy+h*fyTotal/m)*cs;
  vx=nvx;vy=nvy;r+=h*dr;
  maxa=std::fmax(maxa,std::fabs(steering.angle));maxr=std::fmax(maxr,std::fabs(steering.rate));
  if(t>8)tail+=std::fabs(steering.angle-previous);
  previous=steering.angle;
  assert(std::isfinite(vy)&&std::isfinite(r));
  assert(maxa<=input.lock+1e-7&&maxr<=input.outRate+1e-7);
 }
 return {vy,r,steering.angle,maxa,maxr,tail};
}
int main(){
 for(double speed:{5.,15.,30.})for(double mu:{.2,1.,1.5})for(double dt:{.01,.02,.04})for(int scenario=0;scenario<5;++scenario){
  Result l=run(speed,mu,1,dt,scenario),r=run(speed,mu,-1,dt,scenario);
  assert(std::fabs(l.vy+r.vy)<1e-6&&std::fabs(l.angle+r.angle)<1e-6);
  printf("v%.0f mu%.1f dt%.2f scenario%d finalV%.3f yaw%.3f angle%.3f tail%.4f\n",speed,mu,dt,scenario,l.vy,l.r,l.angle,l.tailMotion);
 }
}
