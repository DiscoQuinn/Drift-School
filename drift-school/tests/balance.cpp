#include "../../overrides/src/modules/userinterface/legacymenu/racescreens/school_balance.h"
#include <cassert>
#include <cstdio>
#include <initializer_list>
#include <limits>
int main(){
    auto b=SchoolBalanceMeasure(10,0,.5,0,5);
    assert(b.gValid&&b.yawValid&&b.gLeft<0&&b.yawLeft==20&&b.yawForward==0);
    auto mirror=SchoolBalanceMeasure(10,0,-.5,0,-5);
    assert(mirror.yawLeft==-b.yawLeft&&mirror.gLeft==-b.gLeft);
    b=SchoolBalanceMeasure(10,-2,.5,-9.80665,0);
    assert(b.gForward==1&&b.yawForward==4);
    assert(-2+.5*b.yawForward==0); // station with zero lateral velocity
    assert(10-.5*b.yawLeft==0); // complete ICR has zero planar velocity
    b=SchoolBalanceMeasure(0,0,1,0,0);assert(b.yawValid&&b.yawForward==0&&b.yawLeft==0);
    for(double rate:{0.,.001,-.019})assert(!SchoolBalanceMeasure(10,2,rate,0,0).yawValid);
    assert(SchoolBalanceMeasure(10,2,.02,0,0).yawValid);
    b=SchoolBalanceMeasure(-10,0,.5,0,0);assert(b.yawLeft==-20);
    const double nan=std::numeric_limits<double>::quiet_NaN();
    assert(!SchoolBalanceMeasure(10,2,nan,0,0).yawValid);
    assert(!SchoolBalanceMeasure(10,2,1,nan,0).gValid);
    auto p=SchoolBalancePlot(3,4,10);assert(!p.clipped&&p.forward==.3&&p.left==.4);
    p=SchoolBalancePlot(3,4,2);assert(p.clipped&&std::fabs(p.forward-.6)<1e-10&&std::fabs(p.left-.8)<1e-10);
    p=SchoolBalancePlot(0,0,10);assert(!p.clipped&&p.forward==0&&p.left==0);
    puts("G-ball / yaw kinematics, sign, validity and off-scale checks passed.");
}
