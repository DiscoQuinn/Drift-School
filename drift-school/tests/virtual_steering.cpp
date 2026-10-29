#include "../../overrides/src/libs/robottools/school_steering.h"
#include <cassert>
#include <cstdio>
struct Car {double vy=0,r=0,vx=20; school::SteeringState steer;};
// Deliberately independent nonlinear planar bicycle test plant. This is NOT
// the Speed Dreams vehicle and results must not be described as game testing.
Car run(double mirror,double dt,double frontMu=1,bool airborne=false){
 Car c;c.vy=mirror*4;c.r=mirror*.25;
 const double mass=1500,Izz=2500,a=1.3,b=1.35,g=9.81;
 const int steps=static_cast<int>(5/dt);
 for(int k=0;k<steps;++k){
  double af=std::atan2(c.vy+a*c.r,c.vx)-c.steer.angle;
  double ar=std::atan2(c.vy-b*c.r,c.vx);
  double fzf=mass*g*b/(a+b),fzr=mass*g*a/(a+b);
  double fyf=airborne?0:-frontMu*fzf*std::tanh(8*af);
  double fyr=-fzr*std::tanh(8*ar);
  school::SteeringInput input;
  // Mechanical + pneumatic trail: forces on tire oppose positive slip;
  // negative Fy therefore produces a POSITIVE steering moment here.
  input.roadTorque=-.065*fyf;
  school::step(c.steer,input,dt);
  double dv=(fyf+fyr)/mass-c.vx*c.r;
  double dr=(a*fyf-b*fyr)/Izz;
  c.vy+=dv*dt;c.r+=dr*dt;
  assert(std::isfinite(c.vy)&&std::isfinite(c.r));
  assert(std::fabs(c.steer.angle)<=input.lock+1e-8);
  assert(std::fabs(c.steer.rate)<=input.outRate+1e-8);
 }
 return c;
}
int main(){
 for(double dt:{.001,.005,.01,.02}){
  Car l=run(1,dt),r=run(-1,dt);
  assert(std::fabs(l.vy+r.vy)<1e-8&&std::fabs(l.steer.angle+r.steer.angle)<1e-8);
  assert(std::fabs(l.vy)<4&&std::fabs(l.r)<.25);
  printf("dt %.3f final vy %.6f yaw %.6f steer %.6f\n",dt,l.vy,l.r,l.steer.angle);
 }
 Car low=run(1,.005,.2),air=run(1,.005,1,true);
 printf("low grip final vy %.4f yaw %.4f; airborne steer %.4f\n",low.vy,low.r,air.steer.angle);
 assert(air.steer.angle==0);
 school::SteeringState s;school::SteeringInput in;
 in.roadTorque=200;school::step(s,in,.02);assert(s.angle>0);
 s={};in.roadTorque=-200;school::step(s,in,.02);assert(s.angle<0);
 s={};in.roadTorque=0;in.input=.2;in.analog=true;
 for(int i=0;i<1000;i++)school::step(s,in,.01);
 assert(std::fabs(s.angle-.2*in.lock)<.001); // no indefinite stick integration
 s={};in={};in.input=1;
 for(int i=0;i<100;i++)school::step(s,in,.01);
 assert(s.angle>.5);in.input=-1;
 for(int i=0;i<100;i++)school::step(s,in,.01);
 assert(s.angle<-.4); // driver can reverse/catch
 s={};in={};in.roadTorque=0;
 for(int i=0;i<1000;i++)school::step(s,in,.01);
 assert(s.angle==0&&s.rate==0); // standstill/unloaded no invented steering
}
