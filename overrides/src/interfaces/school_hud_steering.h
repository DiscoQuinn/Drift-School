#pragma once
#include "school_linkage.h"

namespace schoolHud {
// Both motion-panel arrows measure heading relative to the body. Average
// them to cancel symmetric toe and account for the different turning radii.
inline double meanLock(int preset){
    return school::zeeLock(preset)-0.5*school::zeeGap(preset);
}
inline double liveLock(double inner){
    for(int p=0;p<3;++p)
        if(std::abs(inner-school::zeeLock(p))<0.001)return meanLock(p);
    return inner;
}
inline double position(double right,double left,double limit){
    if(!std::isfinite(right)||!std::isfinite(left)||!(limit>0))return 0;
    return std::fmax(-1.,std::fmin(1.,0.5*(right+left)/limit));
}

// Older logs do not label the preset. Estimate it once per clip from the
// inside tire and command. No command drives the animation itself.
struct LockVotes {
    int votes[3]={};
    void sample(double command,double right,double left){
        if(std::abs(command)<.15)return;
        double observed=(command>0?left:right)/command;
        for(int p=0;p<3;++p)
            if(std::abs(observed-school::zeeLock(p))<.04)++votes[p];
    }
    double limit()const{
        int best=0;
        for(int p=1;p<3;++p)if(votes[p]>votes[best])best=p;
        return votes[best]?meanLock(best):0.;
    }
};
}
