#include "../../overrides/src/libs/robottools/school_steering.h"
#include <cassert>
#include <limits>
int main(){
 SchoolSteeringState s;
 for(int i=0;i<500;i++)SchoolSteeringStep(s,0,.3,1,.78,4,8,1,3,6,.01);
 assert(s.angle>.25 && s.angle<.31);
 s={};double a=SchoolSteeringStep(s,1,0,0,.78,0,0,1,1,2,.01);assert(std::fabs(a-.01)<1e-9);
 s.angle=.5;s.velocity=0;a=SchoolSteeringStep(s,-1,0,0,.78,0,0,1,1,2,.01);assert(std::fabs(a-.48)<1e-9);
 s={};for(int i=0;i<1000;i++)SchoolSteeringStep(s,1,0,0,.78,0,0,1,1,2,.01);assert(s.angle==.78);
 double before=s.angle;SchoolSteeringStep(s,std::numeric_limits<double>::quiet_NaN(),0,1,.78,4,8,1,1,2,.01);assert(s.angle==before);
}
