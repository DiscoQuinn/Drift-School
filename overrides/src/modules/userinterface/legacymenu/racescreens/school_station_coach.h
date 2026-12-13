#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <school_training.h>
#ifndef SCHOOL_STATION_TEST
#include <school_scores.h>
#endif
#include <school_feedback_cues.h>

namespace schoolStation {
using schoolTraining::firstCone;
using schoolTraining::lastCone;
using schoolTraining::firstSwitch;
using schoolTraining::spacing;
struct Lesson {
    enum class Kind { None, Corner, Manji };
    Kind kind = Kind::None;
    double time = -1, previousX = 0, previousY = 0;
    double cornerX = 0, radius = 0, halfWidth = 4.5;
    int manjiDirection = 1;
    bool coneHit = false;
    std::array<double,9> amplitudes{};
    std::array<bool,8> transitions{};
    schoolFeedback::Handoff handoff;
    double lastThrottle = 0, lastSteer = 0, pedalChangeAt = -10, steeringChangeAt = -10;
    double wobbleAt = -1, lastWobbleSample = -10;
    int wobbleInput = 0;
    double lastSlip = 0, slideVariation = 0, oppositeYawAt = -10, highThrottleAt = -10;
    int direction = 0, gear = 0;
    bool initiated = false;
    double firstSlideAt = -1, curveTime = 0, slideTime = 0;
    double offLineTime = 0, wrongGearTime = 0, straightTime = 0;
    double approachSpeed = 0;
    double handbrakeAt = -10, brakeAt = -10, clutchAt = -10, previousSpeed = 0;
    double previousYawRate = 0, centerCrossAt = -10, amplitudeMin = 99, amplitudeMax = 0;
    double guideError = 0, guideTime = 0;
    double widest = 0, wideSteerError = 0, wideThrottle = 0, frontPush = 0;
    int handbrakeUses = 0, earlyTransitions = 0, lateTransitions = 0, timedTransitions = 0;
    int previousSlideSide = 0;
    double transitionAt = -10;
    bool previousHandbrake = false, slidePastFinish = false;
    std::string entryStyle, spinHint;
    double cornerGripTime = 0, overAngleTime = 0;
    bool cornerLostDrift = false, overRotated = false;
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
        const double rawX = car._pos_X, y = car._pos_Y;
        const double dt = now-time;
        const double rawOldX = previousX, oldY = previousY;
        const bool continuous = time >= 0 && dt > 0 && dt <= .25 &&
                                magnitude(rawX-rawOldX,y-oldY) < 20;
        previousX = rawX;
        previousY = y;
        time = now;
        if (!continuous || complete) return;
        if (kind == Kind::None && rawOldX > 891 && rawX <= 891) {
            const double atGate = oldY+(y-oldY)*(891-rawOldX)/(rawX-rawOldX);
            if (std::abs(atGate-310) <= 9) manjiDirection = -1;
        }
        const double x = manjiDirection > 0 ? rawX : 1566-rawX;
        const double oldX = manjiDirection > 0 ? rawOldX : 1566-rawOldX;
        const auto crosses = [&](double gate, int sign) {
            return (oldX-gate)*sign < 0 && (x-gate)*sign >= 0;
        };
        const auto gateY = [&](double gate) {
            return oldY+(y-oldY)*(gate-oldX)/(x-oldX);
        };

        if (kind == Kind::None) {
            if (crosses(675,1) && std::abs(gateY(675)-310) <= 9) {
                kind = Kind::Manji;
                gear = 2;
            } else {
                manjiDirection = 1;
                for (int g=1; g<=3; ++g) {
                    const double gate = 790-schoolTraining::cornerRunup[g-1];
                    if (!crosses(gate,1)) continue;
                    const double offset = gateY(gate)-88;
                    if (std::abs(std::abs(offset)-schoolTraining::cornerRadius[g-1]) > schoolTraining::cornerHalfWidth[g-1]) continue;
                    kind = Kind::Corner;
                    gear = g;
                    radius = schoolTraining::cornerRadius[g-1];
                    halfWidth = schoolTraining::cornerHalfWidth[g-1];
                    direction = offset < 0 ? -1 : 1;
                    cornerX = 790;
                }
            }
        }
        if (kind == Kind::None) return;

        const double speed = magnitude(car._speed_x,car._speed_y);
        const double slip = std::atan2(car._speed_y,car._speed_x);
        const bool sliding = speed >= 2 && std::abs(slip) >= .16 && std::abs(slip) <= 1.2;
        const bool hadSlide = initiated;
        const bool handbrake = car._ebrakeCmd != 0;
        if (handbrake) handbrakeAt = now;
        if (car._brakeCmd > .15) brakeAt = now;
        if (car.priv.schoolClutchInput > .5) clutchAt = now;
        if (hadSlide && handbrake && !previousHandbrake) ++handbrakeUses;
        previousHandbrake = handbrake;
        const double frontHeading = car._yaw + .5*(car.priv.wheel[FRNT_RGT].relPos.az +
                                                    car.priv.wheel[FRNT_LFT].relPos.az);
        const double travelHeading = car._yaw+slip;
        const double frontError = std::remainder(frontHeading-travelHeading,2*pi);
        const double rear = .5*(car._wheelSpinVel(REAR_RGT)*car._wheelRadius(REAR_RGT) +
                                car._wheelSpinVel(REAR_LFT)*car._wheelRadius(REAR_LFT))-car._speed_x;
        const int loadedFront = car._wheelFz(FRNT_RGT) > car._wheelFz(FRNT_LFT) ? FRNT_RGT : FRNT_LFT;
        const double frontLimit = car._wheelSlipOpt(loadedFront);
        if (speed > 4 && frontLimit > .01 && car._wheelFz(loadedFront) > 500 &&
            car._wheelSlipNorm(loadedFront) > frontLimit &&
            std::abs(car._wheelSlipSide(loadedFront)) > .12 && std::abs(frontError) > .22)
            frontPush += dt;
        if (!hadSlide && kind == Kind::Corner && direction*car._yaw_rate > .18)
            oppositeYawAt = now;
        if (car._accelCmd > .5) highThrottleAt = now;
        if (!hadSlide && sliding) {
            if (now-handbrakeAt < .5) entryStyle = "Likely a handbrake entry.";
            else if (now-clutchAt < .45 && rear > 1.5) entryStyle = "Likely a clutch kick.";
            else if (now-brakeAt < .55 && (speed < previousSpeed || rear < -1))
                entryStyle = "Likely a brake entry.";
            else if (rear > 2 && car._accelCmd > .35) entryStyle = "Likely a power entry.";
            else if (kind == Kind::Corner && now-oppositeYawAt < 1.2 && direction*car._yaw_rate < -.2)
                entryStyle = "Likely a Scandinavian flick. You turned away first, then into the corner.";
            else if (now-highThrottleAt < .65 && car._accelCmd < .18 && speed < previousSpeed)
                entryStyle = "Likely lift-off oversteer. The rear came around after you lifted.";
            else if (std::abs(car._yaw_rate-previousYawRate) > .35)
                entryStyle = "Yaw built quickly. This looks like a weight transfer entry.";
            else entryStyle = "The initiation style was unclear from the inputs.";
        }
        if (hadSlide) {
            if (std::abs(car._accelCmd-lastThrottle) > 3*dt) pedalChangeAt = now;
            if (std::abs(car._steerCmd-lastSteer) > 3.5*dt) steeringChangeAt = now;
        }
        lastThrottle = car._accelCmd;
        lastSteer = car._steerCmd;
        if (kind == Kind::Corner && hadSlide && sliding && x >= cornerX) {
            const double change = std::abs(slip-lastSlip);
            slideVariation += change;
            if (wobbleAt < 0 && std::abs(lastSlip) >= .16 && std::abs(lastSlip) < 1.2 &&
                now-lastWobbleSample < .35 && change > 1.1*dt) {
                wobbleAt = std::atan2(x-cornerX,direction*(y-88));
                if (now-pedalChangeAt < .22 && pedalChangeAt >= steeringChangeAt) wobbleInput = 1;
                else if (now-steeringChangeAt < .22) wobbleInput = 2;
            }
            if (change > 1.1*dt) lastWobbleSample = now;
        }
        lastSlip = slip;
        previousSpeed = speed;
        previousYawRate = car._yaw_rate;
        if (!spin && hadSlide && speed >= 2 && std::abs(slip) > 1.35 &&
            std::abs(car._yaw_rate) > .5) {
            spin = true;
            if (rear > 3 && car._accelCmd > .65)
                spinHint = std::string("Rear wheel speed surged under throttle. ")+schoolFeedback::easeThrottle();
            else if (std::abs(frontError) > .35 && now-transitionAt < 1.0)
                spinHint = frontError*slip < 0 ?
                    schoolFeedback::steerEarlier() :
                    schoolFeedback::steerLess();
            else spinHint = "I could not isolate the cause from this run. Repeat at a steadier entry speed and compare the steering and throttle.";
        }
        if (kind == Kind::Corner) {
            const double u = x-cornerX, v = direction*(y-88);
            const bool inArc = u >= 0;
            const double theta = inArc ? std::atan2(u,v) : 0;
            const double pathError = inArc ? magnitude(u,v)-radius : std::abs(v)-radius;
            if (u < 0 && v >= 0) approachSpeed = speed;
            if (sliding && !initiated) {
                initiated = true;
                firstSlideAt = inArc ? theta*180/pi : v >= 0 ? u/(schoolTraining::cornerRunup[gear-1]) : 180.0;
            }
            if (sliding && car._gear != gear) wrongGearTime += dt;
            if (inArc) {
                curveTime += dt;
                const bool inside = std::abs(pathError) <= halfWidth;
                if (!inside) offLineTime += dt;
                if (std::abs(slip) > 1.2 && hadSlide) overAngleTime += dt;
                else overAngleTime = 0;
                if (overAngleTime >= .12) overRotated = true;
                // Leave the final ten degrees for a deliberate unwind.
                if (slideTime > .15 && theta < 170*pi/180) {
                    cornerGripTime = sliding ? 0 : cornerGripTime+dt;
                    if (cornerGripTime >= .30) cornerLostDrift = true;
                }
                if (pathError > widest) {
                    widest = pathError;
                    const double targetHeading = -direction*theta;
                    wideSteerError = std::abs(std::remainder(frontHeading-targetHeading,2*pi));
                    wideThrottle = car._accelCmd;
                }
                if (sliding && inside) {
                    slideTime += dt;
                    arcSections[std::min(8, int(theta*9/pi))] = true;
                }
            }
            const double exitGate = cornerX-schoolTraining::cornerRunup[gear-1];
            if (crosses(exitGate,-1)) {
                if (std::abs(direction*(gateY(exitGate)-88)+radius) <= halfWidth) {
                    complete = true;
                    cleanExit = hadSlide && speed >= 2 && std::abs(slip) < .16 && !spin;
                }
            }
            return;
        }

        if (schoolTraining::manjiContact(rawX,y,car._yaw,car._dimension.x*.5,
                                         car._dimension.y*.5).depth > 0)
            coneHit = true;
        const bool inCones = x >= firstCone && x <= lastCone;
        if (sliding && !initiated && x <= lastCone) {
            initiated = true;
            firstSlideAt = x;
        }
        if (inCones && sliding) {
            slideTime += dt;
            if (car._gear != gear) wrongGearTime += dt;

        }
        if (inCones) {
            overAngleTime = hadSlide && speed >= 2 && std::abs(slip) > 1.2 ? overAngleTime+dt : 0;
            if (overAngleTime >= .12) overRotated = true;
            handoff.sample(now,speed,slip,std::abs(frontError),cones);
            if ((oldY < 310 && y >= 310) || (oldY > 310 && y <= 310)) {
                centerCrossAt = now;
                if (transitionAt > -1 && now-transitionAt < .65 && timedTransitions < cones) {
                    if (now-transitionAt > .25) ++earlyTransitions;
                    ++timedTransitions;
                }
            }
            if (sliding) {
                const int side = slip > 0 ? 1 : -1;
                if (previousSlideSide && side != previousSlideSide) {
                    transitionAt = now;
                    const int gap = int(std::lround((x-firstSwitch)/spacing));
                    if (gap >= 0 && gap < 8 && std::abs(x-(firstSwitch+spacing*gap)) <= 5)
                        transitions[gap] = true;
                    if (now-centerCrossAt < .65 && timedTransitions < cones) {
                        if (now-centerCrossAt > .25) ++lateTransitions;
                        ++timedTransitions;
                    }
                }
                previousSlideSide = side;
            }
            const double frontX = x+manjiDirection*1.25*std::cos(car._yaw);
            const double frontY = y+1.25*std::sin(car._yaw);
            if (sliding) {
                guideError += std::abs(frontY-310-5*std::cos((frontX-firstCone)*pi/spacing))*dt;
                guideTime += dt;
            }
            if (std::abs(y-310) > 9) offLineTime += dt;
            straightTime = sliding ? 0 : straightTime+dt;
            if (cones > 0 && straightTime > .75) {
                lostLink = true;
                if (!firstProblemCone) firstProblemCone = cones+1;
            }
        }
        while (cones < 9 && crosses(firstCone+spacing*cones,1)) {
            const double offset = gateY(firstCone+spacing*cones)-310;
            const double amplitude = std::abs(offset);
            amplitudes[cones] = amplitude;
            amplitudeMin = std::min(amplitudeMin, amplitude);
            amplitudeMax = std::max(amplitudeMax, amplitude);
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
        if (x > lastCone && sliding) slidePastFinish = true;
        if (crosses(891,1) && std::abs(gateY(891)-310) <= 9) {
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
            out[2] = !initiated ? "Initiation: No slide was detected on this run." :
                     firstSlideAt > 18 ? "Initiation: The rear stepped out past the orange zone. Start sooner." :
                     firstSlideAt < -.3 ? "Initiation: You were already sliding well before turn-in." :
                     "Initiation: The rear stepped out around turn-in.";
            out[3] = entryStyle;
            out[4] = spin ? "Control: You spun out." :
                     overRotated ? "Control: The car rotated past a recoverable drift angle." :
                     offLineTime > .25 ? "Control: You left the marked lane. Use the white edges as a reference." :
                     cornerLostDrift ? "Control: The slide stopped before the exit. Keep the rear moving through the arc." :
                     arcs >= 7 ? "Control: You held the slide through most of the corner." :
                     "Control: Hold the slide longer through the green section.";
            out[6] = !complete ? "Exit: You did not reach this lane's exit gate." :
                     cleanExit ? "Exit: You straightened the car before the exit cones." :
                     "Exit: Settle the car and unwind the steering before the cones.";
            if (frontPush > .3) out[9] = "The loaded front tire scrubbed. Use less steering and break rear grip.";
            if (widest > halfWidth) {
                if (wideSteerError > .3)
                    out[10] = "When you ran wide, the fronts pointed away from the next part of the arc.";
                else if (wideThrottle < .23)
                    out[10] = "The fronts were aimed down the arc, but drive was low as the car washed wide.";
                else
                    out[10] = "The fronts were aimed down the arc and you were on gas. Try less entry speed.";
            }
            if (spin) out[11] = spinHint;
            const bool wobbly = slideTime > .5 && slideVariation/slideTime > .55;
            if (wobbly && !spin) {
                const char* section = wobbleAt < 0 ? "in the corner" : wobbleAt < 1.05 ? "near entry" :
                                      wobbleAt < 2.1 ? "mid-corner" : "near exit";
                out[5] = std::string("The drift angle wavered ")+section+".";
                if (out[10].empty())
                    out[10] = wobbleInput == 1 ? "A quick gas change came before it. Roll the pedal more gradually." :
                              wobbleInput == 2 ? "A quick steering change came before it. Use a smaller, slower correction." :
                              "Keep one steady drift angle and change one input at a time.";
            } else if (!spin && !cornerLostDrift && arcs >= 8)
                out[5] = "You kept a steady angle through most of the arc. Repeat that pace.";
            const bool zero = spin || overRotated || cornerLostDrift || offLineTime > .25;
            const bool pass = !zero && !wobbly && complete && cleanExit && arcs >= 7 && curveTime > 0 &&
                              slideTime/curveTime >= .65 && wrongGearTime <= .25 && offLineTime <= .25;
            const int score = zero ? 0 : pass ? (arcs == 9 && slideTime/curveTime >= .85 ? 10 : 8) :
                std::min(7,arcs*5/9+int(complete)+int(cleanExit));
            out[8] = schoolScores::verdict(score,"corner-"+std::to_string(gear)+
                                          (direction < 0 ? "-left" : "-right"));
            if (!score) out[8] = std::string("0/10 - ")+(spin ? "Spin" :
                overRotated ? "Over-rotation" : offLineTime > .25 ? "Off course" :
                cornerLostDrift ? "Drift lost before exit" : !initiated ? "No drift detected" :
                "Too little of the corner drifted");
            return true;
        }
        out[0] = "Manji - second gear";
        out[1] = wrongGearTime > .25 ? "Setup: Use second gear through the cone line." :
                 "Setup: You entered through the Manji start gate.";
        out[2] = !initiated ? "Initiation: Get the rear moving before the first cone." :
                 firstSlideAt > firstCone ? "Initiation: The slide started after cone one. Start earlier." :
                 "Initiation: You had a slide going by the first cone.";
        out[3] = entryStyle;
        out[4] = "Control: "+std::to_string(linkedCones)+" of 9 cones passed in alternating slides.";
        out[6] = !complete ? "Exit: You did not reach the finish gate." :
                 cleanExit ? "Exit: You settled the car before the finish cones." :
                 "Exit: Straighten the car before you cross the finish.";
        if (earlyTransitions || lateTransitions)
            out[5] = earlyTransitions >= lateTransitions ?
                "Several switches came before the yellow line. Hold the old slide a touch longer." :
                "Several switches came after the yellow line. Start the change a touch sooner.";
        else if (cones > 3 && amplitudeMax-amplitudeMin > 3)
            out[5] = "The cone clearances varied. Try matching the width of each wave.";
        else if (cones >= 7)
            out[5] = amplitudeMax < 5 ? "Your waves were compact. Try a slightly wider set next."
                                     : "Your waves were wide. Try a tighter set at the same rhythm.";
        if (slidePastFinish && !cleanExit) out[7] = "You kept sliding past the cone line. End the rhythm after cone nine.";
        if (spin) out[9] = spinHint;
        else if (firstProblemCone)
            out[9] = "First break in the pattern: cone "+std::to_string(firstProblemCone)+".";
        if (!missedCone && !lostLink && guideTime > 1 && guideError/guideTime > 3.5)
            out[10] = "Use the blue line between the fronts as a guide. Keep your waves even.";
        if (missedCone) out[10] = "Take each cone on the opposite side from the last.";
        else if (lostLink) out[10] = "The car stayed straight between cones. Link the next slide sooner.";
        if (handbrakeUses) out[11] = "Handbrake used mid-run. Try linking the waves with lift and throttle.";
        else if (frontPush > .3) out[11] = "The front tires scrubbed. Use smaller steering inputs and drive the rear.";
        auto sorted = amplitudes;
        std::sort(sorted.begin(),sorted.end());
        const double median = sorted[4];
        const int similar = std::count_if(amplitudes.begin(),amplitudes.end(),[&](double value){
            return value >= 1.25 && std::abs(value-median) <= std::max(1.0,median*.25);
        });
        const int regular = std::count(transitions.begin(),transitions.end(),true);
        out[4] = "Control: "+std::to_string(similar)+"/9 similar waves; "+
                 std::to_string(regular)+"/8 switches near the cone midpoints.";
        if (handoff.issue && !spin) {
            const int gap = handoff.issueIndex;
            const std::string where = "Between cone "+std::to_string(gap)+" and "+std::to_string(gap+1)+": ";
            if (!firstProblemCone) out[9] = where+handoff.advice();
            else if (out[11].empty()) out[11] = where+handoff.advice();
        } else if (!spin && handoff.clean >= 5 && out[11].empty()) {
            out[11] = "You pointed the fronts down the next wave promptly on several switches. Keep that rhythm.";
        }
        if (coneHit) out[10] = "A blue cone was hit. Give each one enough room for the whole car.";
        const double timingPenalty = .75*(8-regular);
        const bool consistent = similar >= 7 && timingPenalty <= 2.25;
        const bool pass = consistent && !coneHit && complete && cleanExit && firstSlideAt <= firstCone &&
                          linkedCones >= 7 && !missedCone && !lostLink &&
                          offLineTime <= .25 && wrongGearTime <= .25;
        const bool zero = spin || lostLink || overRotated || offLineTime > .25 || coneHit;
        if (!spin && zero)
            out[9] = overRotated ? "Too much rotation. Reduce the angle before the next switch." :
                     offLineTime > .25 ? "You left the marked lane." :
                     coneHit ? "Cone contact ended this attempt." : "The drift link broke between cones.";
        const int score = zero ? 0 : pass ? 8+int(similar == 9)+int(timingPenalty <= .75 && linkedCones == 9) :
            std::min(7,int((similar+.75*regular)*6/15)+int(complete)+int(cleanExit));
        out[8] = schoolScores::verdict(score,"manji");
        if (!score) out[8] = std::string("0/10 - ")+(spin ? "Spin" :
            overRotated ? "Over-rotation" : offLineTime > .25 ? "Off course" :
            coneHit ? "Cone contact" : lostLink ? "Drift link broken" :
            !initiated ? "No drift detected" : "Too few linked waves");
        return true;
    }
};
}
