#pragma once
#include <algorithm>
#include <cmath>
#include <cstring>
#include "school_coach_progress.h"
#include <school_scores.h>
#include <school_feedback_cues.h>
#include "school_station_coach.h"

namespace schoolDonut {
constexpr double pi = 3.141592653589793;
enum Cue : unsigned { Gear = 1, Wide = 2, Lap = 4, Lobe = 8, Eight = 16 };
constexpr double crossoverX = 835.0, centerY = 200.0, radiusFirst = 12.5;

struct Lesson {
    schoolFeedback::Handoff crossovers;
    double previousRingSlip = 0, ringAngleVariation = 0, ringAngleTime = 0;
    double time = -1, gearTime = 0, wideTime = 0, angle = 0, bearing = 0;
    double figureAngle = 0, figureBearing = 0, crossTime = -1;
    int side = 0, firstSide = 0, firstTurn = 0;
    bool figure = false, previousLobeSample = false;
    Run recording;
    int lapDirection = 0;
    double frontTime = 0, frontMiss = 0, pushTime = 0;
    double steerSteps = 0, gasSteps = 0, previousSteer = 0, pedalTime = -1;
    double handbrakeAt = -10, footbrakeAt = -10, lastLateCatch = -10;
    double catchStart = -10, whipAt = -10, lastRapidFlip = -10;
    bool lateCatchOnSpin = false, whipOnSpin = false, quickReversal = false;
    bool earlyCatch = false, caught = false;
    int lastDriftSide = 0, flips = 0;
    double previousRear = 0;
    double approachSpeed = 0, entrySpeed = 0, entryWide = 0, entryTight = 0;
    double settledSpeed = 0, settledTime = 0;
    double clutchPeak = 0, releasedPeak = 0, clutchReleaseAt = -10;
    double tighter = 0, wider = 0, handbrakeTime = 0;
    unsigned handbrakeCorrections = 0;
    bool wasHandbrake = false, clutchWasDown = false;
    double preRear = 0, preBrake = 0;
    const char* entry = "The rear stepped out sideways.";
    bool running = false, spun = false, droveTooHard = false, liftedHard = false;
    double powerSurgeAt = -10, liftAt = -10;
    bool earlyFlip = false, lateFlip = false, movedThroughGate = false;
    int figureGear = 0, ringCandidate = 0;
    bool enteredCrossoverBeforeLock = false;
    double candidateTime = 0;
    int ring = 1, startGear = 0, slipSide = 0;
    double elapsedSlide = 0, outside = 0, yawChange = 0, lastYaw = 0;
    double previousGas = 0, gateTime = -1, gateSpeed = 0, flipDelay = 0;
    double sampledTransitionSpeed = 0;
    std::array<std::string, 12> report;
    double alignedTime = 0;
    bool alignedExit = false, lostExit = false, exitFinished = false;
    unsigned pending = 0, seen = 0;
    bool orbit = false, stopped = true;
    const char* note = nullptr;

    void queue(Cue cue)
    {
        if (!(seen & cue)) pending |= cue;
        seen |= cue;
    }

    void finish()
    {
        if (!running) return;
        running = false;
        if (elapsedSlide < .45) return;
        const bool complete = figure ? (pending & Eight) != 0 : (pending & Lap) != 0;
        const double driftWide = outside / elapsedSlide;
        const bool correctGear = startGear == (figure ? figureGear : ring) && !(pending & Gear);
        const bool clean = complete && (figure || lapDirection != 0) && correctGear && !spun && !lostExit &&
                           driftWide < .2 && (!figure || (movedThroughGate && !earlyFlip && !lateFlip));
        int score = complete ? 60 : std::min(45, int(elapsedSlide * 8));
        score += correctGear ? 12 : 0;
        score += int(18 * (1 - std::min(1.0, driftWide)));
        if (spun || lostExit) score -= 20;
        if (figure && movedThroughGate && !earlyFlip && !lateFlip) score += 10;
        if (!figure && stopped && !spun && !lostExit) score += 10;

        const std::string direction = lapDirection < 0 ? "cw" : "ccw";
        const std::string progressKey = figure && figureGear != 0 ?
            "figure-eight-"+std::to_string(figureGear) : !figure ?
            "donut-"+std::to_string(ring)+"-"+(lapDirection == 0 && angle < 0 ? "cw" : direction) : "";
        if (!progressKey.empty()) retain(progressKey,score,clean,recording);
        const int grade = spun ? 0 : std::max(0,std::min(clean ? 10 : 7,int((score+5)/10)));
        report[9] = frontTime > .3 ?
            (frontMiss > frontTime*.5 ? "Front tires: Aimed away from the next bit of arc for much of the run." :
             frontMiss > frontTime*.2 ? "Front tires: Wandering off the arc in spots. Look a little farther ahead." :
             "Front tires: Nice job keeping them aimed along the arc.") : "";
        if (pushTime > .3)
            report[9] = "Front push: The nose went wide while the loaded fronts scrubbed. Try less steering.";
        report[10] = steerSteps > .12 ? "Hands: Steering corrections stacked up. Aim the fronts along your path, then hold the wheel steadier." : "";
        report[11] = gasSteps > .12 ? "Gas: Several sharp pedal changes. Try feeding it in and easing it back out." : "";
        report[0] = correctGear ? "Setup: Good gear choice for that ring." :
            "Setup: Use gear " + std::to_string(figure ? 1 : ring) + " for that ring before you start.";
        if (entrySpeed >= 2.5 && settledTime > .3) {
            const double pace = settledSpeed / settledTime;
            if (entryWide > .22 && entrySpeed > pace * 1.12)
                report[0] += " You carried more speed in and ran past the arc. Try a little less speed.";
            else if (entryTight > .22 && entrySpeed < pace * .88)
                report[0] += " You were slower coming in and tucked in early. Try carrying a bit more roll.";
        }
        report[1] = std::string("Initiation: ") + entry;
        report[2] = frontTime > .3 && frontMiss/frontTime > .3 ?
            "Aim the front wheels farther along the painted arc as you catch it." :
            frontTime > .3 ? "You mostly kept the front wheels aimed along your next bit of arc." : "";
        report[3] = spun || lostExit ? "Control: You spun out." : driftWide > .2 ?
            "Control: You drifted off the painted radius." :
            complete ? "Control: Nice work holding the slide around the ring." :
            "Control: You got it sliding. Try holding the same arc a bit longer.";
        report[4] = spun || lostExit ?
            (droveTooHard ? schoolFeedback::easeThrottle() :
             lateCatchOnSpin ? schoolFeedback::steerEarlier() :
             liftedHard ? schoolFeedback::smoothLift() :
             "I could not isolate the cause from this run. Repeat at a steadier entry speed and compare your inputs.") :
            (yawChange / elapsedSlide > 3 ? "The body kept swinging. Try smaller steering and gas corrections." :
             driftWide > .2 ? "Look a quarter-circle ahead and make small corrections to hold the line." :
             "");
        if (!figure) {
            report[5] = spun || lostExit ? "Exit: Settle the car before you try to drive away." :
                        alignedExit ? "Exit: Good rolling exit. You let the angle come out before stopping." :
                        "Exit: A deliberate stop is a good way to finish this drill.";
        } else {
            report[5] = complete ? "Exit / Transition: You linked both loops. Nice work." :
                        "Exit / Transition: Keep the first slide going to the crossover.";
            report[6] = earlyFlip ? "You changed sides early. Hold the first slide to the line." :
                        lateFlip ? "You changed sides late. Start the switch closer to the line." :
                        movedThroughGate ? "Good timing. You switched sides near the line." :
                        "As the slide changes sides, aim the fronts down the next loop and roll back onto the gas.";
            if (movedThroughGate && gateSpeed > 0 && sampledTransitionSpeed < gateSpeed * .7)
                report[7] = "You gave up speed in the switch. Try a shorter lift, then get back on drive.";
            else if (movedThroughGate && flipDelay > 0)
                report[7] = lateFlip ? "After the transition, the second slide took a while to settle." :
                    "After the transition, you got it sliding the other way. Now settle into the new ring.";
        }
        if (lateCatchOnSpin && droveTooHard)
            report[2] = schoolFeedback::steerEarlier();
        else if (earlyCatch && !(spun || lostExit))
            report[2] = "The front wheels lined up early and the slide faded. Let the rear move a little farther before adding countersteer.";
        if (quickReversal)
            report[10] = "The car snapped back and forth. Countersteer once toward the new path, then make smaller corrections.";
        if (whipOnSpin)
            report[11] = "The body was already whipping around as it spun. Try a smaller flick next run.";
        if (!figure && handbrakeCorrections && !(spun || lostExit))
            report[4] = "The handbrake helped adjust the slide. Next run, try holding the ring with gas and steering.";
        else if (!(spun || lostExit) && driftWide > .2)
            report[4] = wider > tighter ?
                "You spent more time outside the ring. Look farther around and ease the car back onto it." :
                "You cut inside the ring more than you ran wide. Open the arc a little earlier.";
        if (handbrakeCorrections)
            report[10] = "Handbrake: " + std::to_string(handbrakeCorrections) +
                (handbrakeCorrections == 1 ? " pull during the slide." : " pulls during the slide.") +
                (handbrakeTime > .65 ? " You held it long enough to drag speed off." : "");
        if (!spun && !lostExit && figure && crossovers.issue && crossovers.issueIndex > 1)
            report[7] = "Crossover "+std::to_string(crossovers.issueIndex)+": "+crossovers.advice();
        else if (!spun && !lostExit && figure && crossovers.clean >= 2 && report[11].empty())
            report[11] = "The fronts lined up promptly through multiple switches. Keep that rhythm.";
        if (!figure && !spun && !lostExit && driftWide <= .2 && ringAngleTime > 1 && report[4].empty())
            report[4] = ringAngleVariation/ringAngleTime > .55 ?
                "Your radius held, but the drift angle varied. Hold the gas steady and make smaller steering changes." :
                "You held a steady angle and radius. Repeat that pace and pedal pressure.";
        report[8] = schoolScores::verdict(grade,progressKey);
        if (!grade) report[8] = std::string("0/10 - ")+(spun ? "Spin" :
            lostExit ? "Control lost on exit" : driftWide >= .2 ? "Outside the marked ring" :
            !correctGear ? "Wrong gear and too little drift" : "Insufficient drift time");
        session.result(progressKey,report[8]);
    }

    static double figureRadius(int gear)
    {
        return radiusFirst * (1 << (gear - 1));
    }

    void identifyFigureRing(double x, double y, double dt)
    {
        if (figureGear) return;
        if (std::abs(x-crossoverX) < 3 && std::abs(y-centerY) < 5)
            enteredCrossoverBeforeLock = true;
        if (std::abs(x-crossoverX) < 5) return;
        const double across = std::abs(x-crossoverX), dy = y-centerY;
        int closest = 0;
        double best = 1e6, runnerUp = 1e6;
        for (int gear=1; gear<=3; ++gear) {
            const double radius = figureRadius(gear);
            const double dx = across-radius;
            const double error = std::abs(std::sqrt(dx*dx+dy*dy)-radius);
            if (error < best) {
                runnerUp = best;
                best = error;
                closest = gear;
            } else runnerUp = std::min(runnerUp,error);
        }
        if (best > 4 || runnerUp-best < 1.25) {
            candidateTime = 0;
            return;
        }
        if (closest != ringCandidate) candidateTime = 0;
        ringCandidate = closest;
        candidateTime += dt;
        if (candidateTime >= .18) figureGear = closest;
    }

    void sampleFigure(double x, double y, double speed, double slip)
    {
        const double offset = x - crossoverX;
        const bool insideCrossover = std::abs(offset) < 3 && std::abs(y - centerY) < 5;
        if (insideCrossover) crossTime = time;
        const int nextSide = offset < -1 ? -1 : offset > 1 ? 1 : side;
        const double target = figureRadius(figureGear);
        const double dx = offset - nextSide * target;
        const double dy = y - centerY;
        const double radius = std::sqrt(dx * dx + dy * dy);
        const bool onLobe = nextSide && std::abs(radius - target) <= std::max(4.0,target*.20) &&
                            speed >= 2 && (insideCrossover || (slip >= .16 && slip <= 1.2));
        if (nextSide != side) {
            const bool firstObservedSide = side == 0 && enteredCrossoverBeforeLock;
            if (time - crossTime > 1 || crossTime < 0) firstSide = firstTurn = 0;
            side = nextSide;
            figureAngle = 0;
            if (firstObservedSide && onLobe) {
                const double fromGate = std::remainder(std::atan2(dy,dx)-(side<0?0:pi),2*pi);
                if (std::abs(fromGate) < 1.55) figureAngle = fromGate;
            }
            enteredCrossoverBeforeLock = false;
            previousLobeSample = false;
        }
        if (!onLobe) {
            previousLobeSample = false;
            if (!insideCrossover) {
                figureAngle = 0;
                if (time - crossTime > 1) firstSide = firstTurn = 0;
            }
            return;
        }
        const double nextBearing = std::atan2(dy, dx);
        if (previousLobeSample)
            figureAngle += std::remainder(nextBearing - figureBearing, 2 * pi);
        figureBearing = nextBearing;
        previousLobeSample = true;
        // The crossover corridor is shared. Allow for its width at each end.
        if (std::abs(figureAngle) < 5.25 || !insideCrossover) return;
        const int turn = figureAngle < 0 ? -1 : 1;
        if (firstSide == -side && firstTurn == -turn) {
            pending &= ~Lobe;
            queue(Eight);
        } else {
            firstSide = side;
            firstTurn = turn;
            queue(Lobe);
        }
    }

    void sample(double now, const tCarElt& car)
    {
        const double vx = car._speed_x, vy = car._speed_y;
        const double speed = std::sqrt(vx * vx + vy * vy);
        const double slip = std::abs(std::atan2(car._speed_y, car._speed_x));
        // The center cone and 25 m diameter match scripts/create_skidpad.py.
        const double x = car._pos_X - 675, y = car._pos_Y - 200;
        const double radius = std::sqrt(x * x + y * y);
        if (!std::isfinite(now) || !std::isfinite(radius) || !std::isfinite(speed)) return;
        if (now < time) *this = Lesson{};
        const double dt = time < 0 ? 0 : std::min(now - time, .1);
        time = now;
        stopped = speed < .7;
        if (!stopped) note = nullptr;
        if (stopped && running) {
            recording.sample(now, car);
            if (pending & Lap) exitFinished = true;
            finish();
            return;
        }
        const double worldX = car._pos_X, worldY = car._pos_Y;
        const bool inFigure = std::abs(worldX-crossoverX) <= 111 && std::abs(worldY-centerY) <= 60;
        const bool inDonut = radius >= 3 && radius <= 62;
        const double signedSlip = std::atan2(vy, vx);
        const bool activeSlide = speed >= 2 && slip >= .16 && slip < 1.2;
        const double rear = (car._wheelSpinVel(REAR_RGT)*car._wheelRadius(REAR_RGT) +
                            car._wheelSpinVel(REAR_LFT)*car._wheelRadius(REAR_LFT)) * .5 - vx;
        const double clutch = car.priv.schoolClutchInput;
        const double limitRpm = car._enginerpmRedLine > 0 ? car._enginerpmRedLine : car._enginerpmMax;
        const double rpmFraction = limitRpm > 0 ? car._enginerpm/limitRpm : 0;
        if (clutch > .45) {
            if (!clutchWasDown) clutchPeak = 0;
            clutchWasDown = true;
            clutchPeak = std::max(clutchPeak, rpmFraction);
        } else if (clutchWasDown && clutch < .3) {
            clutchWasDown = false;
            releasedPeak = std::max(clutchPeak, rpmFraction);
            clutchReleaseAt = now;
        }
        if (!running && car._ebrakeCmd) handbrakeAt = now;
        if (!running && car._brakeCmd > .15) footbrakeAt = now;
        if (!running) {
            if (!activeSlide || (!inFigure && !inDonut) || stopped) {
                approachSpeed = speed;
                preRear = rear;
                preBrake = car._brakeCmd;
                return;
            }
            const double recentPeak = now-clutchReleaseAt <= .7 ? releasedPeak : 0;
            const char* kick = rear < 1 ?
                "Clutch kick attempt. The revs were up, but the rear tires barely sped up." :
                recentPeak >= .95 ? "Clutch kick near redline. The rears sped up when you let it out." :
                recentPeak >= .75 ? "Clutch kick high in the revs. The rears sped up on release." :
                "Clutch kick from mid revs. The rears sped up on release.";
            const char* detected =
                now-handbrakeAt < .4 && rear < -1 ? "Handbrake. You pulled it and the rear wheels slowed down." :
                now-footbrakeAt < .4 && rear < .5 ? "Foot brake. You were on the pedal when the rear came around." :
                now-handbrakeAt < .4 ? "You pulled the handbrake at entry. The rear slowdown was unclear." :
                recentPeak >= .5 ? kick :
                rear > 2 && car._accelCmd > .3 ? "Power start. The rear tires spun faster than the road." :
                rear < -2 && (car._brakeCmd > .1 || preBrake > .1) ? "Brake-type start. The rears slowed before the car rotated." :
                rear < -2 ? "Rear wheel speed dropped. Looks like a slowing-type entry." :
                std::abs(preRear) < 2 ? "The rear stepped out without a big wheel-speed change." :
                "The rear stepped out. The inputs don't point to one clear entry type.";
            // Preserve the displayed report until motion starts a new attempt.
            const int selectedRing = radius < 18.75 ? 1 : radius < 37.5 ? 2 : 3;
            const double carry = approachSpeed;
            *this = Lesson{};
            entrySpeed = carry;
            time = now;
            stopped = false;
            running = true;
            figure = inFigure;
            ring = selectedRing;
            startGear = car._gear;
            entry = detected;
            previousSteer = car._steerCmd;
            pedalTime = now;
            lastYaw = car._yaw_rate;
            previousGas = car._accelCmd;
            previousRear = rear;
            wasHandbrake = car._ebrakeCmd != 0;
            catchStart = now;
            recording.reset(now);
        }
        recording.sample(now, car);
        if (dt > .006 && now - pedalTime > .15 && speed > 2) {
            if (std::abs(car._steerCmd-previousSteer)/dt > 3.5) steerSteps += dt;
            if (std::abs(car._accelCmd-previousGas)/dt > 3.0) gasSteps += dt;
        }
        previousSteer = car._steerCmd;
        if (elapsedSlide > .35 && speed > 2 && car._ebrakeCmd) {
            if (!wasHandbrake) ++handbrakeCorrections;
            handbrakeTime += dt;
        }
        wasHandbrake = car._ebrakeCmd != 0;
        if (activeSlide && figure && inFigure) identifyFigureRing(worldX,worldY,dt);
        if (activeSlide) {
            elapsedSlide += dt;
        }
        if (activeSlide && (!figure || figureGear)) {
            const double lobeRadius = figure ? figureRadius(figureGear) : radiusFirst;
            const double measuredRadius = figure ?
                std::sqrt(std::pow(worldX-(crossoverX+(worldX<crossoverX?-lobeRadius:lobeRadius)),2)
                          + std::pow(worldY-centerY,2)) : radius;
            const double cx = figure ? crossoverX+(worldX<crossoverX?-lobeRadius:lobeRadius) : 675;
            const double rx = worldX-cx, ry = worldY-centerY;
            const double worldVx = vx*std::cos(car._yaw)-vy*std::sin(car._yaw);
            const double worldVy = vx*std::sin(car._yaw)+vy*std::cos(car._yaw);
            const double radial = rx*worldVx+ry*worldVy;
            const double turn = rx*worldVy-ry*worldVx;
            const double ratio = measuredRadius * speed;
            const double target = figure ? lobeRadius : 12.5 * (ring == 3 ? 4 : ring);
            if (ratio > 8 && std::abs(turn) > ratio*.65 &&
                (!figure || std::abs(worldX-crossoverX)>4)) {
                const double direction = turn >= 0 ? 1 : -1;
                if (!figure && !(pending & Lap)) lapDirection = turn < 0 ? -1 : 1;
                const double radialCorrection = std::max(-.25,std::min(.25,(measuredRadius-target)/target));
                const double future = std::atan2(ry,rx) + direction*(pi*.5+.12+radialCorrection);
                const double front = car._yaw + .5*(car.priv.wheel[FRNT_RGT].relPos.az +
                                                    car.priv.wheel[FRNT_LFT].relPos.az);
                const double error = std::abs(std::remainder(front-future,2*pi));
                frontTime += dt;
                if (error > .40) frontMiss += dt;
                const int wheel = car._wheelFz(FRNT_RGT) > car._wheelFz(FRNT_LFT) ? FRNT_RGT : FRNT_LFT;
                const double limit = car._wheelSlipOpt(wheel);
                if (radial/ratio > .13 && limit > .01 && car._wheelFz(wheel) > 500 &&
                    car._wheelSlipNorm(wheel) > limit && std::abs(car._wheelSlipSide(wheel)) > .12 &&
                    direction*std::remainder(front-std::atan2(worldVy,worldVx),2*pi) > .18)
                    pushTime += dt;
            }
            if (elapsedSlide <= .9 && entrySpeed >= 2.5) {
                if (measuredRadius > target * 1.18 && radial > 0) entryWide += dt;
                if (measuredRadius < target * .82 && radial < 0) entryTight += dt;
            }
            if (elapsedSlide > .9 && elapsedSlide <= 3 &&
                std::abs(measuredRadius-target) <= target*.18) {
                settledSpeed += speed * dt;
                settledTime += dt;
            }
            if (measuredRadius < target * .72) tighter += dt;
            if (measuredRadius > target * 1.28) wider += dt;
            if (std::abs(measuredRadius-target) > target * .28) outside += dt;
            const int sideNow = signedSlip > 0 ? 1 : -1;
            if (figure) {
                if (!movedThroughGate && gateTime < 0 && std::abs(worldX-crossoverX) < 2 &&
                    std::abs(worldY-centerY) < 5 && elapsedSlide > .8) {
                    gateTime = now;
                    gateSpeed = speed;
                }
                if (!movedThroughGate && slipSide && sideNow != slipSide && elapsedSlide > .8) {
                    movedThroughGate = true;
                    earlyFlip = gateTime < 0 && std::abs(worldX-crossoverX) > 2;
                    flipDelay = gateTime >= 0 ? now-gateTime : 0;
                    lateFlip = flipDelay > 1 || (gateTime >= 0 && std::abs(worldX-crossoverX) > 6);
                    sampledTransitionSpeed = speed;
                }
                if (car._gear != figureGear && dt > 0) queue(Gear);
            }
            slipSide = sideNow;
            yawChange += std::abs(car._yaw_rate-lastYaw);
        }
        const double frontSteer = .5*(car.priv.wheel[FRNT_RGT].relPos.az +
                                      car.priv.wheel[FRNT_LFT].relPos.az);
        const double frontTravelError = std::abs(std::remainder(frontSteer-signedSlip,2*pi));
        if (figure && std::abs(worldX-crossoverX) < 9 && std::abs(worldY-centerY) < 10)
            crossovers.sample(now,speed,signedSlip,frontTravelError,0);
        if (!figure && activeSlide && elapsedSlide > .5 && dt > 0) {
            if (std::abs(previousRingSlip) >= .16 && std::abs(previousRingSlip) < 1.2) {
                ringAngleVariation += std::abs(signedSlip-previousRingSlip);
                ringAngleTime += dt;
            }
            previousRingSlip = signedSlip;
        } else previousRingSlip = 0;
        if (speed > 2.5 && slip > .21 && slip < 1.2) {
            const int currentSide = signedSlip > 0 ? 1 : -1;
            if (lastDriftSide && currentSide != lastDriftSide) {
                if (now-lastRapidFlip < 1 && ++flips >= 2) quickReversal = true;
                else if (now-lastRapidFlip >= 1) flips = 1;
                lastRapidFlip = now;
                catchStart = now;
                caught = false;
            }
            lastDriftSide = currentSide;
            if (frontTravelError < .28 && !caught) {
                caught = true;
                if (now-catchStart < .16 && slip < .30) earlyCatch = true;
            }
            const bool buildingYaw = dt > .005 && std::abs(car._yaw_rate)-std::abs(lastYaw) > .8*dt;
            if (!caught && now-catchStart > .22 && frontTravelError > .34 && buildingYaw)
                lastLateCatch = now;
            if (buildingYaw && std::abs(car._yaw_rate) > 1.3 && std::abs(rear) < 2.5)
                whipAt = now;
        }
        if (!spun && rear > std::max(4.0,std::abs(vx)*.5) &&
            (car._accelCmd > .55 || rear-previousRear > .5)) powerSurgeAt = now;
        previousRear = rear;
        if (elapsedSlide > .3 && speed > 2.5 && slip > 1.35 && std::abs(car._yaw_rate) > .5) {
            if (!spun) {
                droveTooHard = now-powerSurgeAt < .5;
                liftedHard = now-liftAt < .5;
                lateCatchOnSpin = now-lastLateCatch < .55;
                whipOnSpin = now-whipAt < .55 && !droveTooHard;
            }
            spun = true;
            queue(Wide);
        }
        if (!spun && previousGas - car._accelCmd > .22) liftAt = now;
        lastYaw = car._yaw_rate;
        previousGas = car._accelCmd;

        // A lap queues the cue. Keep observing the exit until the driver reviews it.
        if ((pending & Lap) && !exitFinished) {
            if (stopped) {
                exitFinished = true;
                orbit = false;
                angle = 0;
            }
            constexpr double alignedSlip = .12; // About seven degrees.
            if (speed >= 2.0 && slip <= alignedSlip) {
                alignedTime += dt;
                if (alignedTime >= .35) alignedExit = true;
            } else {
                alignedTime = 0;
            }
            if (!alignedExit && speed >= 2.0 && slip > 1.2) lostExit = true;
            return;
        }

        if (stopped) {
            previousLobeSample = false;
            firstSide = firstTurn = side = 0;
            figureAngle = 0;
            crossTime = -1;
        }
        if (figure && inFigure && figureGear) {
            sampleFigure(worldX, worldY, speed, slip);
            return;
        }
        if (figure) {
            previousLobeSample = false;
            figureAngle = 0;
            return;
        }

        const double targetRadius = 12.5 * (ring == 3 ? 4 : ring);
        const bool sliding = radius >= targetRadius*.5 && radius <= targetRadius*1.45 && speed >= 2 &&
                             slip >= .16 && slip <= 1.2;
        gearTime = sliding && car._gear != ring ? gearTime + dt : 0;
        if (gearTime >= .6) queue(Gear);
        if (!sliding || car._gear != ring) {
            orbit = false;
            angle = wideTime = 0;
            return;
        }
        wideTime = radius > targetRadius * 1.28 ? wideTime + dt : 0;
        if (wideTime >= .8) queue(Wide);

        const double next = std::atan2(y, x);
        const bool onRing = std::abs(radius - targetRadius) <= targetRadius * .32;
        if (onRing && orbit) angle += std::remainder(next - bearing, 2 * pi);
        if (!onRing) angle = 0;
        if (std::abs(angle) >= 2 * pi) {
            lapDirection = angle < 0 ? -1 : 1;
            if (exitFinished) {
                alignedTime = 0;
                alignedExit = lostExit = exitFinished = false;
            }
            queue(Lap);
            orbit = false;
            angle = 0;
            return;
        }
        orbit = onRing;
        bearing = next;
    }

};

static Lesson lesson;
static schoolStation::Lesson station;
static bool enabled = false, available = false;
static int toggleButton = -1;
static int button = -1;
static std::array<int, 12> labels;
static std::array<int, 4> headings;
static const char* shownNote = nullptr;
static bool shownCue = false;


static void toggle(void*)
{
    if (!available) return;
    if (enabled) {
        if (station.finish(lesson.report)) session.result(lesson.report[0],lesson.report[8]);
        else lesson.finish();
        session.close();
        if (session.failed) lesson.report[11]="Could not save the coach log. Check the telemetry folder.";
        enabled = false;
        if (!lesson.report[0].empty()) lesson.note = "review";
    } else {
        lesson = Lesson{};
        station = schoolStation::Lesson{};
        session.close();
        session.failed=false;
        enabled = true;
    }
}

static void sample(double time, const tCarElt& car)
{
    if (enabled) {
        session.sample(time, car);
        station.sample(time, car);
        if (station.kind == schoolStation::Lesson::Kind::None) lesson.sample(time, car);
    }
    else lesson.stopped = car._speed_x*car._speed_x + car._speed_y*car._speed_y < .49;
}

static void refresh(void* screen)
{
    static const char* on = "Coach ON";
    static const char* off = "Coach OFF";
    GfuiButtonSetText(screen, toggleButton, enabled ? on : off);
    const auto ink = GfuiColor::build(enabled ? "0xFF6666" : "0x78B7FF");
    GfuiButtonSetColors(screen, toggleButton, ink, ink, ink);
    GfuiVisibilitySet(screen, toggleButton, available ? GFUI_VISIBLE : GFUI_INVISIBLE);
    const bool cue = available && enabled && (station.kind == schoolStation::Lesson::Kind::None ? lesson.pending != 0 : station.ready());
    if (cue != shownCue) {
        shownCue = cue;
        GfuiVisibilitySet(screen, button, cue ? GFUI_VISIBLE : GFUI_INVISIBLE);
    }
    if (shownNote != lesson.note) {
        shownNote = lesson.note;
        for (const int id : headings)
            GfuiVisibilitySet(screen,id,shownNote?GFUI_VISIBLE:GFUI_INVISIBLE);
        for (unsigned i=0; i<labels.size(); ++i) {
            const bool visible = shownNote && !lesson.report[i].empty();
            if (visible) {
                const std::string& raw = lesson.report[i];
                const bool phase = raw.compare(0,6,"Setup:") == 0 ||
                    raw.compare(0,11,"Initiation:") == 0 || raw.compare(0,8,"Control:") == 0 ||
                    raw.compare(0,4,"Exit") == 0;
                const std::string formatted = phase || i >= 9 ? "- "+raw :
                    i > 0 && i < 8 ? "    "+raw : raw;
                GfuiLabelSetText(screen, labels[i], formatted.c_str());
                if (i == 8) {
                    static const float gold[] = {1.f,.83f,.30f,1.f};
                    static const float failure[] = {1.f,.52f,.39f,1.f};
                    static const float neutral[] = {.93f,.96f,1.f,1.f};
                    GfuiLabelSetColor(screen, labels[i],
                        raw.find("0/10") == 0 ? failure : lesson.report[i].find("GOLD") != std::string::npos ? gold : neutral);
                }
            }
            GfuiVisibilitySet(screen, labels[i], visible ? GFUI_VISIBLE : GFUI_INVISIBLE);
        }
    }
}

static void init(void* screen)
{
    session.close();
    lesson = Lesson{};
    station = schoolStation::Lesson{};
    available = false;
    enabled = false;
    toggleButton = GfuiButtonCreate(screen, "Coach OFF", GFUI_FONT_SMALL_C,
                                    458, 390, 145, GFUI_ALIGN_HC, GFUI_MOUSE_UP,
                                    nullptr, toggle, nullptr, nullptr, nullptr);
    GfuiVisibilitySet(screen, toggleButton, GFUI_INVISIBLE);
    shownCue = false;
    shownNote = nullptr;
    button = GfuiButtonCreate(screen, "Feedback ready", GFUI_FONT_SMALL_C, 458, 365, 145,
                              GFUI_ALIGN_HC, GFUI_MOUSE_UP, nullptr, toggle,
                              nullptr, nullptr, nullptr);
    headings[0] = GfuiLabelCreate(screen,"Four parts of the drift",GFUI_FONT_MEDIUM_C,15,354,280,GFUI_ALIGN_HL,48);
    headings[1] = GfuiLabelCreate(screen,"____________________",GFUI_FONT_SMALL_C,15,349,280,GFUI_ALIGN_HL,48);
    headings[2] = GfuiLabelCreate(screen,"General driving feedback",GFUI_FONT_MEDIUM_C,15,189,300,GFUI_ALIGN_HL,48);
    headings[3] = GfuiLabelCreate(screen,"_______________________",GFUI_FONT_SMALL_C,15,184,300,GFUI_ALIGN_HL,48);
    for (const int id : headings) GfuiVisibilitySet(screen,id,GFUI_INVISIBLE);
    for (unsigned i=0; i<labels.size(); ++i) {
        const int y = i < 9 ? 331-15*int(i) : 166-16*int(i-9);
        labels[i] = GfuiLabelCreate(screen, "", GFUI_FONT_SMALL_C, 15, y, 605, GFUI_ALIGN_HL, 128);
        GfuiVisibilitySet(screen, labels[i], GFUI_INVISIBLE);
    }
    GfuiVisibilitySet(screen, button, GFUI_INVISIBLE);
}
}
