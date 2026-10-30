#include "../../overrides/src/libs/robottools/school_leading.h"
#include <iostream>
// Fixed recorded contact inputs, nominal geometry: NOT a new vehicle simulation.
int main(){school::SteeringState s;school::LeadingInput x;x.analog=true;
 x.wheelbase=2.64;x.track=-1.57;x.ackermannGap=4.5*3.141592653589793/180;
 double dt,old,angle;int valid;bool first=true;
 while(std::cin>>dt>>x.forwardSpeed>>x.bodySlip>>x.input>>old){
  school::RoadContact* c[]={&x.right,&x.left};
  for(int i=0;i<2;++i){std::cin>>c[i]->vx>>c[i]->vy>>c[i]->load>>angle>>valid;c[i]->valid=valid;
   c[i]->toe=angle-school::linkedWheel(old,i,x.wheelbase,x.track,x.lock,x.ackermannGap);}
  if(first){s.angle=old;first=false;}
  auto d=school::stepLeading(s,x,dt);
  std::cout<<d.road<<' '<<d.target<<' '<<s.angle<<' '<<d.blend<<' '<<d.trim<<'\n';
 }
}
