#include "../../overrides/src/libs/robottools/school_continuous.h"
#include <cassert>
#include <cmath>
static school::LeadingInput input(){school::LeadingInput x;x.analog=true;x.lock=.785398163397;x.input=.3;x.right.vx=x.left.vx=20;x.right.vy=x.left.vy=-8;x.right.load=x.left.load=3000;x.right.valid=x.left.valid=true;x.ackermannGap=4.5*3.141592653589793/180;return x;}
static school::SteeringState run(school::LeadingInput in,double dt,bool direct=false){school::SteeringState s;for(int k=0;k<int(std::round(2/dt));++k)school::stepContinuous(s,in,dt,direct);return s;}
int main(){
 for(int preset=0;preset<3;++preset){
  const double lock=school::zeeLock(preset),gap=school::zeeGap(preset);
  assert(std::fabs(school::linkedWheel(lock,0,2.649,-1.534,lock,gap)-(lock-gap))<1e-9);
  assert(std::fabs(school::linkedWheel(-lock,1,2.649,-1.534,lock,gap)+(lock-gap))<1e-9);
 }
 auto in=input();const auto base=run(in,.001);
 in.responseMs=0;school::SteeringState quick;auto q=school::stepContinuous(quick,in,.001);
 in.responseMs=60;school::SteeringState slow;auto p=school::stepContinuous(slow,in,.001);
 assert(std::isfinite(q.baseline) && std::fabs(q.baseline)>std::fabs(p.baseline));
 // Driver authority cannot depend on body angle or old trim limit.
 for(double angle:{0.,.14,.25,.35,.7,1.2}){in.bodySlip=angle;in.trimDegrees=0;const auto a=run(in,.001);assert(std::fabs(a.angle-base.angle)<1e-12);assert(std::fabs(a.continuousOffset-base.continuousOffset)<1e-12);}
 in=input();assert(std::fabs(base.continuousOffset-school::continuousAxis(in.input)*in.lock)<1e-10);
 assert(std::fabs(run(in,.01).angle-base.angle)<.002);assert(std::fabs(run(in,.02).angle-base.angle)<.002);
 // DIRECT has full span and no road contribution with unchanged mapping.
 const auto direct=run(in,.01,true);assert(std::fabs(direct.angle-school::continuousAxis(in.input)*in.lock)<1e-10);assert(direct.continuousRoad==0);
 in.input=1;auto full=run(in,.01,true);assert(std::fabs(full.angle-in.lock)<1e-10);
 in.input=-1;auto negative=run(in,.01,true);assert(std::fabs(negative.angle+in.lock)<1e-10);
 // All road influence disappears at standstill/reverse or loss of both contacts; input remains effective.
 for(int k=0;k<3;++k){in=input();if(k==0)in.right.vx=in.left.vx=in.right.vy=in.left.vy=0;if(k==1)in.right.vx=in.left.vx=-20;if(k==2)in.right.valid=in.left.valid=false;auto s=run(in,.01);assert(std::fabs(s.angle-direct.angle)<1e-10);}
 // Lock clipping observable and bounded, including large road+player requests.
 in=input();in.right.vy=in.left.vy=100;in.input=1;school::SteeringState clipped;school::ContinuousDiagnostic d;for(int k=0;k<3000;++k)d=school::stepContinuous(clipped,in,.001);assert(std::fabs(clipped.angle)<=in.lock+1e-12);assert(d.clip>0);
 // Reversal/unwind uses OUT rate, next IN movement bounded; no discontinuous jump.
 in=input();in.input=1;school::SteeringState s;d=school::stepContinuous(s,in,.01,true);assert(d.driverLimited);assert(s.continuousOffset<=in.inRate*.01+1e-12);
 const double old=s.angle;in.input=-1;d=school::stepContinuous(s,in,.001,true);assert(std::fabs(s.angle-old)<=12.5663706144*.001+1e-12);
 const double held=s.angle;school::stepContinuous(s,in,0);assert(s.angle==held);school::stepContinuous(s,in,.3);assert(s.angle==held);in.input=NAN;school::stepContinuous(s,in,.01);assert(s.angle==held);
}
