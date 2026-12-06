#pragma once
#include <cmath>
#include <string>

namespace schoolFeedback {
inline const char* steerEarlier()
{
    return "As the rear starts moving sideways, countersteer sooner. Aim the front wheels along your next path.";
}
inline const char* steerLess()
{
    return "Use less countersteer. Stop adding steering once the front wheels point along your next path.";
}
inline const char* easeThrottle()
{
    return "Ease off the throttle as the drift angle starts growing. Keep the pedal change gradual.";
}
inline const char* smoothLift()
{
    return "Ease off the throttle progressively. A sudden lift can unsettle the rear.";
}
struct Handoff {
    int side = 0, count = 0, clean = 0, issue = 0, issueIndex = 0;
    double lastSlide = -1, beforeSpeed = 0, switchTime = -1;
    int index = 0;
    bool pending = false;
    void sample(double now, double speed, double slip, double frontError, int location)
    {
        if (speed < 2.5 || std::abs(slip) >= 1.2) return;
        const int next = slip > .16 ? 1 : slip < -.16 ? -1 : 0;
        if (!next) return;
        if (side && next != side) {
            ++count;
            index = location > 0 ? location : count;
            switchTime = now;
            pending = true;
            if ((speed < beforeSpeed*.7 || now-lastSlide > .55) && !issue) {
                issue = speed < beforeSpeed*.7 ? 1 : 2;
                issueIndex = index;
            }
        }
        if (pending) {
            if (frontError < .28) {
                if (now-switchTime <= .4) ++clean;
                pending = false;
            } else if (now-switchTime > .4) {
                if (!issue) { issue = 3; issueIndex = index; }
                pending = false;
            }
        }
        side = next;
        lastSlide = now;
        beforeSpeed = speed;
    }
    const char* advice() const
    {
        if (issue == 1) return "Speed dropped in the switch. Start at a steadier pace and ease back onto gas as the new slide takes hold.";
        if (issue == 2) return "The car went straight between slides. Start the change before the old slide fully ends.";
        if (issue == 3) return steerEarlier();
        return "";
    }
};
}
