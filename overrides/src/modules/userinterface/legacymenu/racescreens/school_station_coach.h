#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <string>

namespace schoolStation {
struct Lesson {
    enum class Kind { None, Corner, Manji };
    Kind kind = Kind::None;
    double time = -1, previousX = 0, previousY = 0;
    double cornerX = 0, radius = 0;
    int direction = 0, gear = 0;
    double firstSlideAt = -1, curveTime = 0, slideTime = 0;
    double offLineTime = 0, wrongGearTime = 0, straightTime = 0;
    double approachSpeed = 0;
    bool spin = false, complete = false, cleanExit = false;
    bool missedCone = false, lostLink = false;
    int cones = 0, linkedCones = 0, lastSide = 0, lastDriftSide = 0;
    int firstProblemCone = 0;
    std::array<bool, 9> arcSections{};
    static double magnitude(double x, double y) { return std::sqrt(x*x+y*y); }
    bool ready() const { return complete || slideTime >= .5 || cones > 0 || spin; }

    void sample(double now, const tCarElt& car)
    {
        constexpr double pi = 3.141592653589793;
        const double x = car._pos_X, y = car._pos_Y;
        const double dt = now-time;
        const double oldX = previousX, oldY = previousY;
        const bool continuous = time >= 0 && dt > 0 && dt <= .25 &&
                                magnitude(x-oldX,y-oldY) < 20;
        previousX = x;
        previousY = y;
        time = now;
        if (!continuous || complete) return;
        const auto crosses = [&](double gate, int sign) {
            return (oldX-gate)*sign < 0 && (x-gate)*sign >= 0;
        };
        const auto gateY = [&](double gate) {
            return oldY+(y-oldY)*(gate-oldX)/(x-oldX);
        };

        if (kind == Kind::None) {
            if (crosses(580,1) && std::abs(gateY(580)-325) <= 9) {
                kind = Kind::Manji;
                gear = 2;
            } else {
                for (const int side : {-1,1}) {
                    const double center = side < 0 ? 690 : 840;
                    const double gate = center-37*side;
                    if (!crosses(gate,side)) continue;
                    for (int g=1; g<=3; ++g) {
                        const double r = 14*g;
                        if (std::abs(gateY(gate)-(120+r)) > 4.5) continue;
                        kind = Kind::Corner;
                        gear = g;
                        radius = r;
                        direction = side;
                        cornerX = center;
                    }
                }
            }
        }
        if (kind == Kind::None) return;

        const double speed = magnitude(car._speed_x,car._speed_y);
        const double slip = std::atan2(car._speed_y,car._speed_x);
        const bool sliding = speed >= 2 && std::abs(slip) >= .16 && std::abs(slip) <= 1.2;
        const bool hadSlide = firstSlideAt >= 0;
        spin = spin || (hadSlide && speed >= 2 && std::abs(slip) > 1.35 &&
                        std::abs(car._yaw_rate) > .5);
        if (kind == Kind::Corner) {
            const double u = direction*(x-cornerX), v = y-120;
            const bool inArc = u >= 0 && v >= 0;
            const double theta = inArc ? std::atan2(u,v) : 0;
            const double pathError = inArc ? magnitude(u,v)-radius : (v < 0 ? u : v)-radius;
            if (u < 0 && v >= 0) approachSpeed = speed;
            if (sliding && firstSlideAt < 0)
                firstSlideAt = v < 0 ? 90.0 : inArc ? theta*180/pi : std::max(0.0,37+u)/37-1;
            if (sliding && car._gear != gear) wrongGearTime += dt;
            if (inArc) {
                curveTime += dt;
                const bool inside = std::abs(pathError) <= 4.5;
                if (!inside) offLineTime += dt;
                if (sliding && inside) {
                    slideTime += dt;
                    arcSections[std::min(8, int(theta*18/pi))] = true;
                }
            }
            if (oldY > 90 && y <= 90) {
                const double atGate = oldX+(x-oldX)*(90-oldY)/(y-oldY);
                if (std::abs(direction*(atGate-cornerX)-radius) <= 4.5) {
                    complete = true;
                    cleanExit = hadSlide && speed >= 2 && std::abs(slip) < .16 && !spin;
                }
            }
            return;
        }

        const bool inCones = x >= 600 && x <= 776;
        if (inCones && sliding) {
            slideTime += dt;
            if (firstSlideAt < 0) firstSlideAt = x;
            if (car._gear != gear) wrongGearTime += dt;
        } else if (sliding && firstSlideAt < 0 && x < 600) {
            firstSlideAt = x;
        }
        if (inCones) {
            if (std::abs(y-325) > 9) offLineTime += dt;
            straightTime = sliding ? 0 : straightTime+dt;
            if (cones > 0 && straightTime > .75) {
                lostLink = true;
                if (!firstProblemCone) firstProblemCone = cones+1;
            }
        }
        while (cones < 9 && crosses(600+22*cones,1)) {
            const double offset = gateY(600+22*cones)-325;
            const int side = offset > 0 ? 1 : -1;
            const int driftSide = slip > 0 ? 1 : -1;
            const bool correctSide = std::abs(offset) >= 1.25 && std::abs(offset) <= 9 &&
                                     (!cones || side != lastSide);
            const bool linked = correctSide && sliding && (!cones || driftSide != lastDriftSide);
            if (linked) ++linkedCones;
            else if (!firstProblemCone) firstProblemCone = cones+1;
            if (!correctSide) missedCone = true;
            lastSide = side;
            lastDriftSide = sliding ? driftSide : 0;
            ++cones;
        }
        if (crosses(796,1) && std::abs(gateY(796)-325) <= 9) {
            complete = true;
            cleanExit = hadSlide && speed >= 2 && std::abs(slip) < .16 && !spin;
        }
    }

    bool finish(std::array<std::string, 12>& out) const
    {
        if (kind == Kind::None) return false;
        out = {};
        if (kind == Kind::Corner) {
            const int arcs = std::count(arcSections.begin(),arcSections.end(),true);
            out[0] = std::string("Full Corner - ")+(direction < 0 ? "left" : "right")+
                     ", gear "+std::to_string(gear);
            out[1] = wrongGearTime > .25 ? "Setup: Use the lane's marked gear before the rear steps out." :
                     approachSpeed >= 2 ? "Setup: You reached turn-in at "+std::to_string(int(approachSpeed*3.6+.5))+" km/h." :
                     "Setup: Build a steady rolling approach from the entry cones.";
            out[2] = firstSlideAt < 0 ? "Initiation: No slide was detected on this run." :
                     firstSlideAt > 18 ? "Initiation: The rear stepped out past the orange zone. Start sooner." :
                     firstSlideAt < -.3 ? "Initiation: You were already sliding well before turn-in." :
                     "Initiation: The rear stepped out around turn-in.";
            out[4] = spin ? "Control: You spun out. Work on catching the rear sooner." :
                     offLineTime > .25 ? "Control: You left the marked lane. Use the white edges as a reference." :
                     arcs >= 7 ? "Control: You held the slide through most of the corner." :
                     "Control: Hold the slide longer through the green section.";
            out[6] = !complete ? "Exit: You did not reach this lane's exit gate." :
                     cleanExit ? "Exit: You straightened the car before the exit cones." :
                     "Exit: Settle the car and unwind the steering before the cones.";
            const bool pass = complete && cleanExit && arcs >= 7 && curveTime > 0 &&
                              slideTime/curveTime >= .65 && wrongGearTime <= .25 && offLineTime <= .25;
            out[8] = pass ? "PASSED - clean corner" : "Needs improvement";
            return true;
        }
        out[0] = "Manji - second gear";
        out[1] = wrongGearTime > .25 ? "Setup: Use second gear through the cone line." :
                 "Setup: You entered through the Manji start gate.";
        out[2] = firstSlideAt < 0 ? "Initiation: Get the rear moving before the first cone." :
                 firstSlideAt > 600 ? "Initiation: The slide started after cone one. Start earlier." :
                 "Initiation: You had a slide going by the first cone.";
        out[4] = "Control: "+std::to_string(linkedCones)+" of 9 cones passed in alternating slides.";
        out[6] = !complete ? "Exit: You did not reach the finish gate." :
                 cleanExit ? "Exit: You settled the car before the finish cones." :
                 "Exit: Straighten the car before you cross the finish.";
        if (spin) out[9] = "You spun out during the run.";
        else if (firstProblemCone)
            out[9] = "First break in the pattern: cone "+std::to_string(firstProblemCone)+".";
        if (missedCone) out[10] = "Take each cone on the opposite side from the last.";
        else if (lostLink) out[10] = "The car stayed straight between cones. Link the next slide sooner.";
        const bool pass = complete && cleanExit && linkedCones == 9 && !missedCone &&
                          !lostLink && offLineTime <= .25 && wrongGearTime <= .25;
        out[8] = pass ? "PASSED - linked Manji" : "Needs improvement";
        return true;
    }
};
}
