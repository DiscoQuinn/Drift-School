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
#include "school_review.h"

#include "school_slide_motion.h"
namespace schoolStation {
using schoolTraining::firstCone;
using schoolTraining::lastCone;
using schoolTraining::firstSwitch;
using schoolTraining::spacing;
struct Lesson {
    enum class Kind { None, Corner, Manji };
    schoolCoaching::SlideResponse motion;
    mutable bool uneven=false, shortArc=false, unevenWaves=false;
    mutable int waveCount=0, timeCount=0;
    Kind kind = Kind::None;
    double time = -1, previousX = 0, previousY = 0;
    double cornerX = 0, radius = 0, halfWidth = 4.5;
    int manjiDirection = 1;
    schoolReview::Inputs inputs;
    double lineError=0,lineTime=0,apexError=0,apexDelta=99,exitSpeed=0,arcExitSpeed=0;
    double lossLocation=-1,firstFailure=-1,upSpeed=0,ratios=0,gasChange=0;
    double prevSwitch=-1,periodSum=0,periodMin=999,periodMax=0;
    double widths[2]={},peakGas=0,minGas=1,straightBefore=0;
    int sideCount[2]={},switches=0,periods=0,gasWaves=0,rescues=0,failCone=0;
    std::string technique;
    bool coneHit = false,linkLift=false,linkBrake=false;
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
    double approachSpeed = 0, entryAngle=-1,entryPace=0,paceChange=0,gatePace=-1;
    double handbrakeAt = -10, brakeAt = -10, clutchAt = -10, previousSpeed = 0;
    double previousYawRate = 0, centerCrossAt = -10, amplitudeMin = 99, amplitudeMax = 0;
    double guideError = 0, guideTime = 0;
    double widest = 0, wideSteerError = 0, wideThrottle = 0, frontPush = 0;
    int handbrakeUses = 0, earlyTransitions = 0, lateTransitions = 0, timedTransitions = 0;
    int previousSlideSide = 0;
    // A transfer passes through neutral before the new drift is established.
    // Keep that position provisional until an opposing slide confirms it.
    double priorSlip=0, reversalX=0;
    bool pendingReversal=false;
    int earlyGaps=0, lateGaps=0;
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

    void sample(double now, const tCarElt& car,int area=-1)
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
        if (area!=4 && kind == Kind::None && rawOldX > schoolTraining::exitGate && rawX <= schoolTraining::exitGate) {
            const double atGate = oldY+(y-oldY)*(schoolTraining::exitGate-rawOldX)/(rawX-rawOldX);
            // Establish the reverse entry in world coordinates just once.
            // Mirroring the decimal gate back to local X and rechecking can
            // miss a crossing by one floating-point unit at exactly 675 m.
            if (std::abs(atGate-310) <= 9) {
                manjiDirection=-1;
                kind=Kind::Manji;
                gear=2;
            }
        }
        const double x = manjiDirection > 0 ? rawX : schoolTraining::mirrorX-rawX;
        const double oldX = manjiDirection > 0 ? rawOldX : schoolTraining::mirrorX-rawOldX;
        const auto crosses = [&](double gate, int sign) {
            return (oldX-gate)*sign < 0 && (x-gate)*sign >= 0;
        };
        const auto gateY = [&](double gate) {
            return oldY+(y-oldY)*(gate-oldX)/(x-oldX);
        };

        if (kind == Kind::None) {
            if (area!=4 && crosses(schoolTraining::entryGate,1) && std::abs(gateY(schoolTraining::entryGate)-310) <= 9) {
                kind = Kind::Manji;
                gear = 2;
            } else if(area!=3) {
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
        if(gatePace<0)gatePace=speed;
        if(!hadSlide) {
            entryPace=speed;paceChange=speed-gatePace;
            entryAngle=std::abs(std::remainder(car._yaw+slip-(manjiDirection<0?pi:0.),2*pi))*180/pi;
        }
        inputs.sample(now,dt,car,slip,speed,hadSlide);
        const bool handbrake = car._ebrakeCmd != 0;
        if (handbrake) handbrakeAt = now;
        if (car.priv.schoolBrakeInput > .15) brakeAt = now;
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
        if (car.priv.schoolThrottleMapped > .5) highThrottleAt = now;
        if (!hadSlide && sliding) {
            if (now-handbrakeAt < .5) entryStyle = "Likely a handbrake entry.";
            else if (now-inputs.lastClutch < .45 && rear > 1.5) entryStyle = "Likely a clutch kick.";
            else if (now-brakeAt < .55 && (speed < previousSpeed || rear < -1))
                entryStyle = "Likely a brake entry.";
            else if (rear > 2 && car.priv.schoolThrottleMapped > .35) entryStyle = "Likely a power entry.";
            else if (kind == Kind::Corner && now-oppositeYawAt < 1.2 && direction*car._yaw_rate < -.2)
                entryStyle = "Likely a Scandinavian flick. You turned away first, then into the corner.";
            else if (now-highThrottleAt < .65 && car.priv.schoolThrottleMapped < .18 && speed < previousSpeed)
                entryStyle = "Likely lift-off oversteer. The rear came around after you lifted.";
            else if (std::abs(car._yaw_rate-previousYawRate) > .35)
                entryStyle = "Yaw built quickly. This looks like a weight transfer entry.";
            else entryStyle = "The initiation style was unclear from the inputs.";
        }
        if (hadSlide) {
            if (std::abs(car.priv.schoolThrottleMapped-lastThrottle) > 3*dt) pedalChangeAt = now;
            if (std::abs(car.priv.schoolSteerInput-lastSteer) > 3.5*dt) steeringChangeAt = now;
        }
        lastThrottle = car.priv.schoolThrottleMapped;
        lastSteer = car.priv.schoolSteerInput;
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
            inputs.spinWindow(now);
            inputs.capture(now);
            if (rear > 3 && car.priv.schoolThrottleMapped > .65)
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
                const double margin=halfWidth-1.25;
                const double normalized=magnitude(u/(radius-margin),v/(radius+margin));
                const double error=normalized>.001 ? magnitude(u,v)*(1.-1./normalized) : -radius;
                if(sliding) motion.observe(now,slip,car._yaw_rate,error,
                    .5*(car.priv.wheel[FRNT_RGT].relPos.az+car.priv.wheel[FRNT_LFT].relPos.az),car.priv.schoolSteerInput);
                lineError+=std::abs(error)*dt;lineTime+=dt;arcExitSpeed=speed;
                if(std::abs(theta-pi*.5)<apexDelta) {apexDelta=std::abs(theta-pi*.5);apexError=error;}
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
                if(lossLocation<0 && (spin || cornerLostDrift || overRotated || offLineTime>.25)) {
                    lossLocation=theta*180/pi;inputs.capture(now);
                }
                if (pathError > widest) {
                    widest = pathError;
                    const double targetHeading = -direction*theta;
                    wideSteerError = std::abs(std::remainder(frontHeading-targetHeading,2*pi));
                    wideThrottle = car.priv.schoolThrottleMapped;
                }
                if (sliding && inside) {
                    slideTime += dt;
                    arcSections[std::min(8, int(theta*9/pi))] = true;
                }
            }
            const double exitGate = cornerX-schoolTraining::cornerRunup[gear-1];
            if (crosses(exitGate,-1)) {
                if (std::abs(direction*(gateY(exitGate)-88)+radius) <= halfWidth) {
                    exitSpeed=speed;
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
            motion.observe(now,slip,car._yaw_rate,y-310-5*std::cos((x-firstCone)*pi/spacing),
                    .5*(car.priv.wheel[FRNT_RGT].relPos.az+car.priv.wheel[FRNT_LFT].relPos.az),car.priv.schoolSteerInput);
            slideTime += dt;
            if (car._gear != gear) wrongGearTime += dt;

        }
        if (inCones) {
            overAngleTime = hadSlide && speed >= 2 && std::abs(slip) > 1.2 ? overAngleTime+dt : 0;
            if (overAngleTime >= .12) overRotated = true;
            peakGas=std::max(peakGas,inputs.lastGas);minGas=std::min(minGas,inputs.lastGas);
            if(sliding && straightTime>.30 && straightTime<=.75 && cones>0) ++rescues;
            handoff.sample(now,speed,slip,std::abs(frontError),cones);
            if (previousSlideSide && previousSlideSide*priorSlip>0 && previousSlideSide*slip<=0) {
                reversalX=oldX+(x-oldX)*priorSlip/(priorSlip-slip);
                pendingReversal=true;
            }
            priorSlip=slip;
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
                    if(cones>=1 && cones<=8 && now-prevSwitch>.20) {
                        if(prevSwitch>=0) {
                            double period=now-prevSwitch;
                            periodSum+=period; ++periods;periodMin=std::min(periodMin,period);periodMax=std::max(periodMax,period);
                        }
                        prevSwitch=now;
                        technique=inputs.method(now);
                        if(upSpeed>1) {ratios+=speed/upSpeed;++switches;}
                    }
                    // Confirm only within the same cone interval. Driving through
                    // the centreline alone is not evidence of a linked drift.
                    const int gap=cones-1;
                    if (pendingReversal && gap>=0 && gap<8) {
                        const double offset=reversalX-(firstSwitch+spacing*gap);
                        if (std::abs(offset)<=5) transitions[gap]=true;
                        else if(offset<0) ++earlyGaps;
                        else ++lateGaps;
                    }
                    if (now-centerCrossAt < .65 && timedTransitions < cones) {
                        if (now-centerCrossAt > .25) ++lateTransitions;
                        ++timedTransitions;
                    }
                }
                pendingReversal=false;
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
                if(!lostLink) {
                    linkLift=inputs.lastGas<.1;
                    linkBrake=now-inputs.lastBrake<.45 || now-inputs.lastHand<.45;
                }
                lostLink = true;
                if (!firstProblemCone) firstProblemCone = cones+1;
            }
        }
        while (cones < 9 && crosses(firstCone+spacing*cones,1)) {
            const double offset = gateY(firstCone+spacing*cones)-310;
            const double amplitude = std::abs(offset);
            if(cones>0) {gasChange+=peakGas-minGas;++gasWaves;}
            peakGas=minGas=inputs.lastGas;upSpeed=speed;
            int flank=offset>0?1:0; widths[flank]+=amplitude;++sideCount[flank];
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
        if(!failCone && (spin || coneHit || overRotated || lostLink || offLineTime>.25)) {
            failCone=std::min(9,cones+1); inputs.capture(now);
        }
        if (x > lastCone && sliding) slidePastFinish = true;
        if (crosses(schoolTraining::exitGate,1) && std::abs(gateY(schoolTraining::exitGate)-310) <= 9) {
            complete = true;
            cleanExit = hadSlide && speed >= 2 && std::abs(slip) < .16 && !spin;
        }
    }

    // This builds a final report and can persist a grade, despite being const.
    // A return to grip can be a clean corner exit or a broken Manji link.
    // Keep that decision with the station that knows what comes next.
    bool finish(std::array<std::string, 12>& out) const
    {
        if (kind == Kind::None) return false;
        using namespace schoolReview;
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
            uneven=wobbly;
            shortArc=arcs<9 || slideTime<.85*curveTime;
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
            const double meanError=lineError/std::max(.001,lineTime);
            const bool apexSeen=apexDelta<.20;
            const bool precise=apexSeen && std::abs(apexError)<=1.75 && meanError<=2.25;
            const int score = zero ? 0 : pass ? (arcs == 9 && slideTime/curveTime >= .85 ? (precise?10:9) : 8) :
                std::min(7,arcs*5/9+int(complete)+int(cleanExit));
            out[8] = schoolScores::verdict(score,"corner-"+std::to_string(gear)+
                                          (direction < 0 ? "-left" : "-right"));
            if (!score) out[8] = std::string("0/10 - ")+(spin ? "Spin" :
                overRotated ? "Over-rotation" : offLineTime > .25 ? "Off course" :
                cornerLostDrift ? "Drift lost before exit" : !initiated ? "No drift detected" :
                "Too little of the corner drifted");
            const std::string key="corner-"+std::to_string(gear)+(direction<0?"-left":"-right");
            out[7]="Drifted "+num(arcs)+"/9 sections. Mean guide error "+tenths(meanError)+" m."+
                (apexSeen?" Apex "+tenths(std::abs(apexError))+" m "+(apexError>0?"outside":"inside")+".":"");
            if(complete) out[6]+= " "+num(exitSpeed*3.6)+" km/h ("+
                (exitSpeed>=arcExitSpeed?"+":"")+num((exitSpeed-arcExitSpeed)*3.6)+" km/h since arc end).";
            if(lossLocation>=0) out[4]+=" At "+num(lossLocation)+" deg.";
            std::string detail=!inputs.event.empty()?inputs.event:!out[10].empty()?out[10]:
                !out[9].empty()?out[9]:inputs.summary();
            std::string issue=spin?"spin":overRotated?"rotation":offLineTime>.25?"line":cornerLostDrift?"continuity":
                wrongGearTime>.25?"gear":!initiated||firstSlideAt>18?"entry":wobbly?"angle":
                !complete||!cleanExit?"exit":!precise?"apex":arcs<9?"coverage":"clean";
            std::string goal=spin ? (spinHint.find("surged")!=std::string::npos?"Ease off as rotation builds.":"Repeat with a steadier entry and watch the first catch.") :
                overRotated?"Reduce angle earlier as the car rotates.":
                offLineTime>.25?"Keep the car between the white edges before chasing the guide.":
                cornerLostDrift?"Carry the slide through the next section.":
                wrongGearTime>.25?"Select the marked gear on the approach.":
                !initiated||firstSlideAt>18?"Start the slide in the orange zone.":
                wobbly?"Use one smaller correction and hold the angle.":
                !complete||!cleanExit?"Unwind through the exit cones.":
                !precise?(apexSeen && apexError>1.75?"Clip closer to the inside guide at mid-corner.":"Follow the guide from wide entry through apex to wide exit."):
                arcs<9?"Hold the drift through all nine sections.":"Repeat the same line in the opposite direction.";
            review(out,key,score,issue,goal,detail,sideAdvice(gear));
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
        waveCount=similar;
        timeCount=regular;
        unevenWaves=similar<9;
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
        const double asym=sideCount[0] && sideCount[1] ?
            widths[1]/sideCount[1]-widths[0]/sideCount[0]:0;
        const bool growing=cones==9 && amplitudes[6]+amplitudes[7]+amplitudes[8]>
            amplitudes[0]+amplitudes[1]+amplitudes[2]+4.5;
        const bool irregular=periods>1 && periodMax-periodMin>.35;
        out[4]="Control: "+num(linkedCones)+"/9 linked, "+num(similar)+"/9 similar, "+num(regular)+"/8 on time.";
        out[5]=std::string("Switches: ")+(switches?num(100*ratios/switches)+"% speed retained":"no speed sample")+
            (periods?", "+tenths(periodSum/periods)+" s apart":"")+(technique.empty()?"":". Last: "+technique+".");
        out[7]="Throttle range per wave "+num(gasWaves?gasChange*100/gasWaves:0)+
            "%. Clutch "+num(inputs.clutches)+", handbrake "+num(inputs.pulls)+", recoveries "+num(rescues)+".";
        std::string issue=spin?"spin":overRotated?"rotation":offLineTime>.25?"line":coneHit?"cone":lostLink?"link":
            missedCone?"miss":wrongGearTime>.25?"gear":!initiated||firstSlideAt>firstCone?"entry":
            !complete||!cleanExit?"exit":growing?"growth":std::abs(asym)>1?"width":
            regular<5||irregular?"timing":similar<7?"shape":handoff.issue?"switch":linkedCones<7?"link":"clean";
        std::string detail=failCone?"Near cone "+num(failCone)+". "+inputs.event:
            firstProblemCone?"First broken pattern at cone "+num(firstProblemCone)+".":
            growing?"The final three waves were wider than the opening three.":
            std::abs(asym)>1?"Mean left/right clearance differs by "+tenths(std::abs(asym))+" m.":
            irregular?"Switch interval spread "+tenths(periodMax-periodMin)+" s.":
            !out[9].empty()?out[9]:!out[10].empty()?out[10]:out[11];
        std::string goal=spin||overRotated?"Reduce the angle before the next switch.":
            offLineTime>.25?"Keep both sides of the wave inside the white boundaries.":
            coneHit?"Leave clearance for the rear of the car as it swings past.":
            lostLink?"Begin the next slide before the car stays straight.":
            missedCone?"Alternate sides at every cone.":
            wrongGearTime>.25?"Set second gear before the first cone.":
            !initiated||firstSlideAt>firstCone?"Start the first slide before cone one.":
            !complete||!cleanExit?"Settle the car after cone nine and cross the finish.":
            growing?"Reduce the size of each new flick.":
            std::abs(asym)>1?"Match clearance on the two sides.":
            regular<5||irregular?(lateGaps>earlyGaps?"Start switching sooner at the midpoints.":
            earlyGaps>lateGaps?"Hold the old slide closer to the midpoint.":"Make one switch at each midpoint."):
            similar<7?"Match the width of seven waves.":handoff.issue?handoff.advice():
            inputs.clutches||inputs.pulls?"Repeat using lift and throttle between cones.":
            "Repeat in the other direction with the same rhythm.";
        const auto eight=read("figure-eight-2");
        review(out,"manji",score,issue,goal,detail,eight.runs && eight.mean()<8?"Revisit Figure 8.":"");
        return true;
    }
};
}
