#pragma once
#include <cmath>

// Observe the result of corrections. Ignore the catch and each change of side.
// A steady rotation or a steady change of radius is not a wobble.
namespace schoolCoaching {
struct SlideResponse {
    int beats=0, samples=0, side=0;
    double last=-10, start=0, stamp=0, yaw=0, path=0, dy=0, dp=0, beat=-10;
    void observe(double now,double slip,double rate,double error) {
        const int turn=slip>0?1:-1;
        if(now-last>.14 || turn!=side) {
            side=turn;
            start=stamp=now;
            samples=0;
        }
        last=now;
        if(now-start<.5 || now-stamp<.10) return;
        double dt=now-stamp;
        double rotation=(rate-yaw)/dt, radial=(error-path)/dt;
        bool yawCheck=rotation*dy<0 && std::abs(rotation-dy)>3.5;
        bool pathCheck=radial*dp<0 && std::abs(radial-dp)>1.4;
        if(samples>=2 && now-beat>.32 && (yawCheck || pathCheck)) {
            ++beats;
            beat=now;
        }
        stamp=now;
        yaw=rate;
        path=error;
        dy=rotation;
        dp=radial;
        ++samples;
    }
};
}
