#include "../../overrides/src/libs/robottools/school_leading.h"
#include <cassert>
#include <cstdio>
#include <limits>
school::LeadingInput slide(double sign,double vx=20) {
 school::LeadingInput in;in.right.vx=in.left.vx=vx;
 in.right.vy=in.left.vy=sign*5;in.right.load=in.left.load=3500;
 in.right.valid=in.left.valid=true;return in;
}
int main(){
 // Logged regression: a tiny threshold crossing must not remove countersteer.
 for(double slip:{-3.,-8.,8.}){
  school::LeadingInput in=slide(1);in.analog=true;in.left.vy=in.right.vy=slip;
  school::SteeringState a,b;a.angle=b.angle=-.3;in.input=.0199;
  auto da=school::stepLeading(a,in,.02);in.input=.0201;auto db=school::stepLeading(b,in,.02);
  assert(std::fabs(da.target-db.target)<.001);
  assert(std::fabs(a.angle-b.angle)<.001);
 }
 // A fixed small analog input at standstill settles to an angle, not full lock.
 {school::LeadingInput in;in.analog=true;in.input=.2;school::SteeringState a;
  for(int i=0;i<2000;++i)school::stepLeading(a,in,.01);
  assert(a.angle>.1&&a.angle<.2);}

 for(double dt:{.001,.007,.02,.04}) {
  school::SteeringState left,right;auto a=slide(1),b=slide(-1);
  for(int k=0;k<int(4/dt);++k){
   const double before=left.angle;auto d=school::stepLeading(left,a,dt);auto e=school::stepLeading(right,b,dt);
   assert(std::fabs(left.angle+right.angle)<1e-7);
   assert(left.angle>=before-1e-10 && left.angle<=d.road+1e-8);
   assert(std::fabs(left.rate)<=12.5663706144+1e-9);
   assert(d.leftShare>.949 && e.leftShare<.051);
  }
  assert(std::fabs(school::linkedWheel(left.angle,1,a.wheelbase,a.track)-std::atan2(5.,20.))<.005);
  // High slip retains direction following; no tire-aligning-moment falloff.
  a=slide(1);a.right.vy=a.left.vy=12;left={};
  for(int k=0;k<int(4/dt);++k)school::stepLeading(left,a,dt);
  assert(left.angle>.5);
  a.input=-1;a.analog=true;
  for(int k=0;k<int(4/dt);++k)school::stepLeading(left,a,dt);
  assert(left.angle<-.7); // driver priority wins while held
  a.input=0;
  for(int k=0;k<int(4/dt);++k)school::stepLeading(left,a,dt);
  assert(left.angle>.5); // release resumes road following
 }
 school::SteeringState s;auto in=slide(1);
 in.left.valid=false;auto d=school::stepLeading(s,in,.02);assert(d.leftShare==0&&s.angle>0);
 s={};in=slide(1);in.left.load=0;in.right.load=0;school::stepLeading(s,in,.02);assert(s.angle==0);
 s={};in=slide(1);in.left.vy=in.right.vy=0;in.left.vx=in.right.vx=0;school::stepLeading(s,in,.02);assert(s.angle==0);
 // Invalid unavailable tire must not contaminate loaded fallback.
 in=slide(-1);in.left.valid=false;in.left.vx=in.left.load=std::numeric_limits<double>::quiet_NaN();
 d=school::stepLeading(s,in,.02);assert(std::isfinite(s.angle)&&s.angle<0);
 // Reverse rolling line is well-defined and bounded, not physical caster proof.
 s={};in=slide(1,-20);for(int i=0;i<400;++i)school::stepLeading(s,in,.01);assert(std::fabs(s.angle)<1e-6); // explicit reverse centering fallback
 // Leading preference passes smoothly through straight-ahead instead of switch.
 s={};in=slide(1);in.left.vy=in.right.vy=.001;d=school::stepLeading(s,in,.02);assert(std::fabs(d.leftShare-.5)<.002);
 // Measured load influences the blend near a transition, not assumed load.
 s={};in=slide(1);in.left.vy=in.right.vy=0;in.left.load=7000;in.right.load=1000;
 d=school::stepLeading(s,in,.02);assert(d.leftShare>.87&&d.leftShare<.88);
 s={};in=slide(1);in.left.load=40;d=school::stepLeading(s,in,.02);assert(d.leftShare<.2); // loaded trailing tire takes over before lift-off
 // Ackermann inverse includes each tire's linkage, for both signs/wheels.
 for(int wheel=0;wheel<2;++wheel)for(double angle:{-.6,-.2,.2,.6})
  assert(std::fabs(school::inverseWheel(school::linkedWheel(angle,wheel,in.wheelbase,in.track),wheel,in)-angle)<1e-8);
 // Rapid lead changes/contact transitions remain bounded and finite.
 s={};in=slide(1);for(int k=0;k<1000;++k){
  in.left.vy=in.right.vy=5*std::sin(k*.03);in.left.valid=k%100<70;
  double old=s.angle;school::stepLeading(s,in,.02);
  assert(std::isfinite(s.angle)&&std::fabs(s.angle-old)<=12.5663706144*.02+1e-9);
 }
 // Recorded v11 retained-angle regressions: loaded stationary releases center.
 for(double initial:{-.74,.14,.74})for(double dt:{.001,.007,.02,.04}) {
  auto x=slide(1,0);x.left.vy=x.right.vy=0;x.analog=true;
  school::SteeringState q;q.angle=initial;
  for(int k=0;k<int(2/dt);++k)school::stepLeading(q,x,dt);
  assert(std::fabs(q.angle)<1e-6);
 }
 // Loaded standstill analog endpoint remains proportional despite centering.
 {auto x=slide(1,0);x.left.vy=x.right.vy=0;x.input=.2;x.analog=true;
  school::SteeringState q;for(int k=0;k<1000;++k)school::stepLeading(q,x,.01);
  assert(q.angle>.1&&q.angle<.2);}
 // Alignment response setting changes response; driver rates do not cap it.
 {auto x=slide(1);school::SteeringState fast,slow;
  x.responseMs=40;school::stepLeading(fast,x,.04);
  x.responseMs=400;school::stepLeading(slow,x,.04);assert(fast.angle>2*slow.angle);}
 // Gain zero does not freeze a loaded moving car's old angle.
 {auto x=slide(1);x.gain=0;x.analog=true;school::SteeringState q;q.angle=.5;
  for(int k=0;k<200;++k)school::stepLeading(q,x,.01);assert(std::fabs(q.angle)<1e-6);}
 // Airborne neutral holds; no invented contact centering force.
 {school::SteeringState q;q.angle=.4;school::LeadingInput x;
  school::stepLeading(q,x,.02);assert(q.angle==.4);}
 // Sideways crossing: no opposite-lock branch flip with released input.
 for(double sign:{-1.,1.}) {
  auto x=slide(sign);x.analog=true;school::SteeringState q;q.angle=sign*.7;
  double previous=0;
  for(int k=0;k<=1000;++k){
   const double a=sign*(70+k*.05)*3.141592653589793/180;
   x.right.vx=x.left.vx=20*std::cos(a);x.right.vy=x.left.vy=20*std::sin(a);
   auto z=school::stepLeading(q,x,.001);
   assert(q.angle*sign>=-1e-8);
   if(k)assert(std::fabs(z.target-previous)<.01);
   previous=z.target;
  }
 }
 // Player IN/OUT must not throttle automatic catch.
 {auto x=slide(1);x.analog=true;x.inRate=x.outRate=.01;
  school::SteeringState q;for(int k=0;k<50;++k)school::stepLeading(q,x,.01);
  assert(q.angle>.2);
  x.input=-1;double old=q.angle;school::stepLeading(q,x,.02);
  assert(std::fabs(q.angle-old)<=.01*.02+1e-9);}
 // Reproducible coupled four-contact planar surrogate, NOT Speed Dreams.
 for(double gap:{-1.,school::driftAckermannGap("sc-kanagawa-z35gts")})
 for(double dt:{.002,.01,.02,.04})for(double sign:{-1.,1.}){
  double vx=20,vy=4*sign,r=.2*sign;school::SteeringState steering;
  for(int k=0;k<int(6/dt);++k){
   auto x=slide(sign);x.ackermannGap=gap;double y[4]={-.8,.8,-.8,.8},ax[4]={1.3,1.3,-1.3,-1.3};
   x.right.vx=vx-r*y[0];x.left.vx=vx-r*y[1];x.right.vy=x.left.vy=vy+r*1.3;
   school::stepLeading(steering,x,dt);
   double fx=0,fy=0,mz=0;
   for(int i=0;i<4;++i){
    double heading=i<2?school::linkedWheel(steering.angle,i,x.wheelbase,x.track,x.lock,x.ackermannGap):0;
    double wx=vx-r*y[i],wy=vy+r*ax[i];double slip=std::atan2(wy,wx)-heading;
    double lateral=-3678.75*std::tanh(8*slip);
    double bx=-lateral*std::sin(heading),by=lateral*std::cos(heading);
    fx+=bx;fy+=by;mz+=ax[i]*by-y[i]*bx;
   }
   vx+=fx/1500*dt;vy+=fy/1500*dt;r+=mz/2500*dt;
   double yaw=r*dt,c=std::cos(yaw),sn=std::sin(yaw),old=vx;
   vx=c*old+sn*vy;vy=-sn*old+c*vy;
   assert(std::isfinite(vx)&&std::isfinite(vy)&&std::isfinite(r));
   assert(std::fabs(steering.angle)<=x.lock+1e-8);
  }
  printf("coupled dt %.3f sign %.0f end vx %.3f vy %.3f yaw %.3f steer %.3f\n",dt,sign,vx,vy,r,steering.angle);
  assert(std::fabs(vy)<.1&&std::fabs(r)<.05);
 }
 puts("Leading-road checks passed (surrogate and math; no game playtest).");
}


