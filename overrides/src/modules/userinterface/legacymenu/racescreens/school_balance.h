#pragma once
#include <cmath>
struct SchoolBalance {
    double gForward=0,gLeft=0,yawForward=0,yawLeft=0;
    bool gValid=false,yawValid=false;
};
// Flat-plane CG acceleration, shown in felt-load direction (opposite a).
// ICR comes from v(point)=v(CG)+omega cross offset, NOT from acceleration.
inline SchoolBalance SchoolBalanceMeasure(double vx,double vy,double yawRate,double ax,double ay) {
    SchoolBalance b;
    b.gValid=std::isfinite(ax)&&std::isfinite(ay);
    if(b.gValid){b.gForward=-ax/9.80665;b.gLeft=-ay/9.80665;}
    b.yawValid=std::isfinite(vx)&&std::isfinite(vy)&&std::isfinite(yawRate)&&std::fabs(yawRate)>=.02;
    if(b.yawValid){b.yawForward=-vy/yawRate;b.yawLeft=vx/yawRate;}
    return b;
}
struct SchoolPlotPoint {double forward=0,left=0;bool clipped=false;};
inline SchoolPlotPoint SchoolBalancePlot(double forward,double left,double range) {
    SchoolPlotPoint p;
    if(!std::isfinite(forward)||!std::isfinite(left)||!std::isfinite(range)||range<=0)return p;
    const double length=std::sqrt(forward*forward+left*left);
    p.clipped=length>range;
    const double divisor=p.clipped?length:range;
    p.forward=forward/divisor;p.left=left/divisor;return p;
}
