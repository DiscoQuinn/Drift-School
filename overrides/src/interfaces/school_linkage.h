#pragma once
#include <cmath>
#include <cstring>
namespace school {
// Radians. Negative gap retains the original Speed Dreams Ackermann linkage.
inline double driftAckermannGap(const char* carName) {
    return carName && std::strcmp(carName,"sc-kanagawa-z35gts")==0
        ? 4.5*3.14159265358979323846/180.0 : -1.0;
}
inline double ackermannOther(double angle,double base,double track,double lock,double gap=-1) {
    const double t=std::fabs(std::tan(angle));
    const double original=std::atan2(base*t,base-t*track);
    if(gap<0)return original;
    const double fullT=std::fabs(std::tan(lock));
    const double fullOther=std::atan2(base*fullT,base-fullT*track);
    const double fullGap=std::fabs(lock)-fullOther;
    if(fullGap<=1e-9)return original;
    const double fraction=std::fmax(0.0,std::fmin(1.0,gap/fullGap));
    return std::fabs(angle)-fraction*(std::fabs(angle)-original);
}
inline double linkedWheel(double angle,int wheel,double base,double track,
                          double lock=.7853981633974483,double gap=-1) {
    const double other=ackermannOther(angle,base,track,lock,gap);
    return angle>0 ? (wheel==0?other:angle) : (wheel==0?angle:-other);
}
}
