#include "../../overrides/src/modules/userinterface/legacymenu/racescreens/school_motion.h"
#include <cassert>
#include <limits>
int main(){
 auto m=SchoolWheelMotion(10,0,0,1,1,0);assert(m.valid&&m.heading==0&&m.slip==0);
 auto left=SchoolWheelMotion(0,0,1,1,1,0),right=SchoolWheelMotion(0,0,1,1,-1,0);
 assert(left.x==-1&&left.y==1&&right.x==1&&right.y==1);
 assert(std::fabs(left.heading-2.35619449019)<1e-8);
 auto aligned=SchoolWheelMotion(10,10,0,0,0,.7853981633974483);assert(std::fabs(aligned.slip)<1e-9);
 auto reverse=SchoolWheelMotion(-10,0,0,0,0,0);assert(std::fabs(std::fabs(reverse.heading)-3.141592653589793)<1e-9);
 assert(!SchoolWheelMotion(.1,.1,0,0,0,0).valid);
 assert(!SchoolWheelMotion(std::numeric_limits<double>::quiet_NaN(),0,0,0,0,0).valid);
}
