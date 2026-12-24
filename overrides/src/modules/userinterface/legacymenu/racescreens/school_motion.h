#pragma once
#include <cmath>
inline double SchoolPlanSpeed(double x,double y) { return std::sqrt(x*x+y*y); }
struct SchoolMotion {
    double x,y,speed,heading,slip;
    bool valid;
};
inline SchoolMotion SchoolWheelMotion(double vx,double vy,double yawRate,
    double x,double y,double tireHeading) {
    SchoolMotion m;
    m.x=vx-yawRate*y; m.y=vy+yawRate*x;
    m.speed=SchoolPlanSpeed(m.x,m.y);
    m.valid=std::isfinite(m.speed)&&std::isfinite(tireHeading)&&m.speed>=0.5;
    m.heading=m.valid?std::atan2(m.y,m.x):0;
    m.slip=m.valid?std::atan2(std::sin(m.heading-tireHeading),std::cos(m.heading-tireHeading)):0;
    return m;
}
