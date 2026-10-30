#include "../../overrides/src/libs/robottools/school_leading.h"
#include <cassert>
#include <cstdio>
using namespace school;
static LeadingInput drift(double sign=1) {
 LeadingInput x;x.analog=true;x.ackermannGap=4.5*3.141592653589793/180;
 x.forwardSpeed=20;x.bodySlip=sign*.65;
 x.right={};x.left={};x.right.valid=x.left.valid=true;
 x.right.load=x.left.load=3500;x.right.vx=x.left.vx=20;
 x.right.vy=x.left.vy=sign*14;return x;
}
static LeadingDiagnostic settle(SteeringState& s,LeadingInput x,double dt=.01,double seconds=3) {
 LeadingDiagnostic d;for(int i=0;i<int(seconds/dt);++i)d=stepLeading(s,x,dt);return d;
}
int main(){
 const double rad=3.141592653589793/180;
 for(double dt:{.001,.007,.02,.04})for(double sign:{-1.,1.}) {
  auto x=drift(sign);SteeringState s;auto d=settle(s,x,dt);
  double base=s.angle;assert(d.blend>.99999);
  for(double input:{-1.,-.5,0.,.5,1.}) {
   x.input=input;d=settle(s,x,dt);
   double u=std::fabs(input)<=.02?0:std::copysign((std::fabs(input)-.02)/.98,input);
   assert(std::fabs((s.angle-base)-u*5*rad)<1e-5);
   assert(std::fabs(s.angle-base)<=5*rad+1e-5);
  }
  x.input=0;settle(s,x,dt);assert(std::fabs(s.angle-base)<1e-5);
  // One angle, total movement bounded, changing input/mode/contact.
  for(int k=0;k<int(4/dt);++k){
   x.input=std::sin(k*dt*9);x.bodySlip=sign*(.1+.7*(.5+.5*std::sin(k*dt*4)));
   x.left.valid=k%17!=0;double old=s.angle;stepLeading(s,x,dt);
   assert(std::isfinite(s.angle)&&std::fabs(s.angle)<=x.lock+1e-9);
   assert(std::fabs(s.angle-old)<=12.5663706144*dt+1e-8);
  }
 }
 // Normal steering and reverse remain available outside drift engagement.
 for(double speed:{0.,-10.,20.}){
  auto x=drift();x.forwardSpeed=speed;x.bodySlip=0;x.input=-1;
  SteeringState s;auto d=settle(s,x);assert(d.blend==0&&s.angle<-.78);
 }
 // Configurable zero trim follows road even at full stick; 15 remains bounded.
 for(double limit:{0.,2.,5.,15.}){
  auto x=drift();x.trimDegrees=limit;SteeringState s;settle(s,x);double base=s.angle;
  x.input=-1;settle(s,x);assert(std::fabs(s.angle-(base-limit*rad))<1e-5);
 }
 // Required road direction beyond lock reaches lock without player intervention.
 {auto x=drift();x.right.vy=x.left.vy=30;SteeringState s;settle(s,x);assert(s.angle>x.lock-.001);}
 // Trim IN and OUT independently limit offset slew.
 {auto x=drift();x.inRate=rad;x.outRate=2*rad;SteeringState s;settle(s,x);
  x.input=1;stepLeading(s,x,.02);assert(std::fabs(s.trim-.02*rad)<1e-8);
  x.input=0;stepLeading(s,x,.005);assert(std::fabs(s.trim-.01*rad)<1e-8);}
 // Entry/exit is gradual, no one-frame mode switch. Left/right symmetry.
 {auto a=drift(1),b=drift(-1);SteeringState l,r;
  a.bodySlip=b.bodySlip=0;settle(l,a);settle(r,b);
  a.bodySlip=.7;b.bodySlip=-.7;a.input=.3;b.input=-.3;
  for(int k=0;k<200;++k){auto d=stepLeading(l,a,.01);auto e=stepLeading(r,b,.01);
   assert(std::fabs(l.angle+r.angle)<1e-7);
   if(k==0)assert(d.blend>0&&d.blend<.1);
   assert(std::fabs(d.blend-e.blend)<1e-10);
  }
  a.forwardSpeed=-10;auto d=stepLeading(l,a,.01);assert(d.blend>.9&&d.blend<1);
  settle(l,a);assert(l.driftBlend<1e-8);
 }
 // Airborne and gain-off fade out, finite and no invented road target.
 {auto x=drift();SteeringState s;settle(s,x);x.left.valid=x.right.valid=false;
  settle(s,x);assert(s.driftBlend<1e-8&&std::isfinite(s.angle));}
 puts("Bounded slide trim checks passed; controller math, not driving validation.");
}
