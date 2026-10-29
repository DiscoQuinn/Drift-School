#include "../../overrides/src/libs/robottools/school_steering.h"
#include <cassert>
#include <cstdio>
#include <limits>
// Active production helper, not a Speed Dreams playback or tire validation.
int main() {
 for(double dt:{.001,.007,.02,.04}) {
  for(double sign:{-1.,1.}) {
   school::SteeringState s; school::SteeringInput in;
   in.analog=true;in.input=sign;in.roadTorque=-sign*150;
   for(int k=0;k<static_cast<int>(3/dt);++k)school::step(s,in,dt);
   assert(sign*s.angle>.5); // driver wins this specified opposing road load
   in.input=0;in.roadTorque=0;
   const double released=s.angle;
   for(int k=0;k<static_cast<int>(3/dt);++k) {
    auto d=school::step(s,in,dt);assert(d.hand==0);
   }
   assert(std::fabs(s.rate)<1e-10);
   assert(std::fabs(s.angle-released)<.01); // no invented centering unloaded
  }
  // Asymmetric rate limits constrain total motion, including road torque.
  school::SteeringState s;school::SteeringInput in;
  s.angle=-.5;in.inRate=.3;in.outRate=.7;in.roadTorque=1000;
  for(int k=0;k<static_cast<int>(3/dt);++k){
   double previous=s.angle;
   school::step(s,in,dt);
   assert(std::fabs(s.angle)<=in.lock+1e-10);
   assert(std::fabs(s.rate)<=.7+1e-10);
   if(previous>.01)assert(std::fabs(s.rate)<=.3+1e-10);
  }
  // Dissipative free column: zero road/input cannot increase kinetic energy.
  for(double damping:{0.,10.,180.,500.}){
   s={};in={};s.rate=.4;in.damping=damping;
   for(int k=0;k<static_cast<int>(1/dt);++k){
    double before=std::fabs(s.rate);school::step(s,in,dt);
    assert(std::fabs(s.rate)<=before+1e-12);
   }
  }
 }
 // Invalid callback durations must not move the column.
 school::SteeringState s;s.angle=.2;s.rate=.1;
 school::SteeringInput in;in.roadTorque=100;
 for(double dt:{0.,-.01,.3,std::numeric_limits<double>::quiet_NaN()}){
  school::step(s,in,dt);assert(s.angle==.2&&s.rate==.1);
 }
 puts("Steering edge checks passed: load-specific input authority, release, asymmetric rates, damping, invalid dt.");
}
