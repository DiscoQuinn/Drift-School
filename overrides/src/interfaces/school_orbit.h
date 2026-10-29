#pragma once
#include <cmath>
struct SchoolOrbit {
    double radius,bearing,travel,slip,orbitRate;
};
static SchoolOrbit schoolOrbit(double x,double y,double heading,double vx,double vy,double cx,double cy){
    double dx=x-cx,dy=y-cy,r2=dx*dx+dy*dy;
    double wx=vx*std::cos(heading)-vy*std::sin(heading);
    double wy=vx*std::sin(heading)+vy*std::cos(heading);
    return {std::sqrt(r2),std::atan2(dy,dx),heading+std::atan2(vy,vx),std::atan2(vy,vx),r2>1e-6?(dx*wy-dy*wx)/r2:0};
}

