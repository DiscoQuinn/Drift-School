// Open-loop replay: recorded contacts are fixed, NOT a new vehicle simulation.
#include "../../overrides/src/libs/robottools/school_leading.h"
#include <iostream>
#include <iomanip>
int main(){
 school::SteeringState s;school::LeadingInput x;x.analog=true;x.wheelbase=2.64;x.track=-1.57;
 const double rad=3.141592653589793/180;x.right.toe=-.1*rad;x.left.toe=.1*rad;
 double time,dt,old,initial;bool first=true;
 std::cout<<"t,old_command,new_command,new_road,new_target\n";
 while(std::cin>>time>>dt>>initial>>old>>x.input>>x.right.vx>>x.right.vy>>x.right.load>>x.right.valid>>x.left.vx>>x.left.vy>>x.left.load>>x.left.valid){
  if(first){s.angle=initial*rad;first=false;}
  auto d=school::stepLeading(s,x,dt);
  std::cout<<std::setprecision(10)<<time<<','<<old<<','<<s.angle/rad<<','<<d.road/rad<<','<<d.target/rad<<'\n';
 }
}
