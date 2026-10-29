#pragma once
#include <algorithm>
#include <cmath>
// Experimental velocity-following virtual steering, not a caster model.
struct SchoolSteeringState { double angle=0, velocity=0; };
inline double SchoolSteeringStep(SchoolSteeringState& state, double input,
    double target, double fade, double lock, double strength, double damping,
    double authority, double inRate, double outRate, double dt)
{
    if (!(dt>0) || !std::isfinite(input) || !std::isfinite(target)) return state.angle;
    dt=std::min(dt,0.02);
    input=std::max(-1.0,std::min(1.0,input));
    // Driver keys/stick request a movement rate. Opposite input first unwinds
    // using outRate, then builds the opposite lock using inRate.
    const bool unwind=state.angle*input<0;
    const double driverRate=input*(unwind?outRate:inRate)*authority;
    const double accel=strength*fade*(target-state.angle)-damping*state.velocity;
    state.velocity += accel*dt;
    state.velocity=std::max(-outRate,std::min(outRate,state.velocity));
    double next=state.angle+(state.velocity+driverRate)*dt;
    if (unwind && next*state.angle<0) next=0; // don't skip unwind/build boundary
    state.angle=std::max(-lock,std::min(lock,next));
    if (std::fabs(state.angle)>=lock && state.angle*state.velocity>0) state.velocity=0;
    return state.angle;
}
