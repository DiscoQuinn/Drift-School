#pragma once
#include <cmath>

// Observe the result of corrections. Ignore the catch and each change of side.
// A steady rotation or a steady change of radius is not a wobble.
namespace schoolCoaching {
struct SlideResponse {
    int steeringBeats=0;
    double steer=0,driver=0,change=-10;
    int beats=0, samples=0, side=0;
    double last=-10, start=0, stamp=0, yaw=0, path=0, dy=0, dp=0, beat=-10;
    void observe(double now,double slip,double rate,double error,double front=0,double input=0) {
        const int turn=slip>0?1:-1;
        if(now-last>.14 || turn!=side) {
            side=turn;
            start=stamp=now;
            samples=0;change=-10;
        }
        last=now;
        if(now-start<.5 || now-stamp<.10) return;
        double dt=now-stamp;
        double rotation=(rate-yaw)/dt, radial=(error-path)/dt;
        // Require both a driver's correction and actual road-wheel motion.
        if(samples && std::abs(front-steer)>.075 && std::abs(input-driver)>.10)change=now;
        steer=front;driver=input;
        bool yawCheck=rotation*dy<0 && std::abs(rotation-dy)>3.5;
        bool pathCheck=radial*dp<0 && std::abs(radial-dp)>1.4;
        if(samples>=2 && now-beat>.32 && (yawCheck || pathCheck)) {
            ++beats;
            if(now-change<.24)++steeringBeats;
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
