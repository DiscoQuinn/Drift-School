#pragma once
#include <algorithm>
#include <cmath>
#include <cstring>
#ifndef SCHOOL_STATION_TEST
#include "school_coach_progress.h"
#include <school_scores.h>
#endif
#include "school_review.h"
#include <school_feedback_cues.h>
#include "school_station_coach.h"
#include <school_demo.h>

namespace schoolDonut {
constexpr double pi = 3.141592653589793;
enum Cue : unsigned { Gear = 1, Wide = 2, Lap = 4, Lobe = 8, Eight = 16 };
constexpr double crossoverX = 835.0, centerY = 200.0, radiusFirst = 12.5;

struct Lesson {
    schoolCoaching::SlideResponse motion;
    bool lostAngle=false, heldPower=false;
    double evidenceAt=-10;
    schoolFeedback::Handoff crossovers;
    double previousRingSlip = 0, ringAngleVariation = 0, ringAngleTime = 0;
    double time = -1, gearTime = 0, wideTime = 0, angle = 0, bearing = 0;
    double figureAngle = 0, figureBearing = 0, crossTime = -1;
    int side = 0, firstSide = 0, firstTurn = 0;
    bool figure = false, previousLobeSample = false;
    schoolReview::Inputs inputs;
    double bestArc=0, gap=0, fadedAt=0, lastActive=-10, lastRadius=0;
    double lapStart=-1,lastLap=0,lapDiff=0,firstLap=0;
    double confidence=0,sideArc[2]={},sideTime[2]={},sideError[2]={};
    double kickRpm=0,kickBegin=0,kickRise=0,lastKickRise=0,entryHandTime=0;
    int laps=0,recovered=0,trackSide=0;
    bool committed=false;
    std::string transitionMethod;
    int lapDirection = 0;
    double frontTime = 0, frontMiss = 0, pushTime = 0;
    double steerSteps = 0, gasSteps = 0, previousSteer = 0, pedalTime = -1;
    double handbrakeAt = -10, footbrakeAt = -10, lastLateCatch = -10;
    double catchStart = -10, whipAt = -10, lastRapidFlip = -10;
    bool lateCatchOnSpin = false, whipOnSpin = false, quickReversal = false;
    bool earlyCatch = false, caught = false;
    int lastDriftSide = 0, flips = 0;
    double previousRear = 0;
    bool joinedMidSlide=false;
    double entryAngle=-1;
    double lastRest=-10,lastPower=-10,entryOffset=0,entryTime=-1,firstCatch=-1;
    double gasTime=0,highGasTime=0,peakRear=0,earlySlip=0,initialTurn=0;
    bool standing=false,firstLate=false,spunAtBreak=false,initialMeasured=false;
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
        if(figure && !figureGear) {
            report[0]="Figure 8";
            report[8]="Unscored - uncertain ring";
            session.result(report[0],report[8]);
            return;
        }
        if (elapsedSlide < .45 && !spun) {
            report[0]="Brief slide - no scored attempt";
            report[8]="Unscored - less than 0.45 s of drift";
            report[10]="Next: Establish the slide before reviewing.";
            return;
        }
        const bool complete = figure ? (pending & Eight) != 0 : (pending & Lap) != 0;
        const double driftWide = outside / std::max(.001,elapsedSlide);
        const bool correctGear = startGear == (figure ? figureGear : ring) && !(pending & Gear);
        // Completion, gear and line are prerequisites for a pass. Keep the clean cap
        // separate from the points below. A complete wrong-gear lap can otherwise
        // round to a passing grade. See the worked example in COACHING.md.
        const bool clean = complete && (figure || lapDirection != 0) && correctGear && !spun && !lostExit &&
                           driftWide < .2 && (!figure || (movedThroughGate && !earlyFlip && !lateFlip));
        int score = complete ? 60 : std::min(45, int(elapsedSlide * 8));
        score += correctGear ? 12 : 0;
        score += int(18 * (1 - std::min(1.0, driftWide)));
        if (spun || lostExit) score -= 20;
        if (figure && movedThroughGate && !earlyFlip && !lateFlip) score += 10;
        if (!figure && (stopped || alignedExit) && !spun && !lostExit) score += 10;

        const std::string direction = lapDirection < 0 ? "cw" : "ccw";
        const std::string progressKey = figure && figureGear != 0 ?
            "figure-eight-"+std::to_string(figureGear) : !figure ?
            "donut-"+std::to_string(ring)+"-"+(lapDirection == 0 && angle < 0 ? "cw" : direction) : "";
        
        const int grade = spun || lostExit ? 0 : std::max(0,std::min(clean ? 10 : 7,int((score+5)/10)));
        report[8] = schoolScores::verdict(grade,progressKey);
        if (!grade) report[8] = std::string("0/10 - ")+(spun ? "Spin" :
            lostExit ? "Control lost on exit" : driftWide >= .2 ? "Outside the marked ring" :
            !correctGear ? "Wrong gear and too little drift" : "Insufficient drift time");
        explain(grade,progressKey,correctGear,complete,driftWide);
        session.result(progressKey,report[8]);
    }

    void explain(int grade,const std::string& key,bool gearOK,bool complete,double off)
    {
        using namespace schoolReview;
        const int g=figure?figureGear:ring;
        if (!g) {
            report[0]="Figure 8 - loop size unclear";
            report[8]="Unscored - no established loop";
            report[10]="Next: Follow one painted loop through the first turn.";
            return;
        }
        const double r=figureRadius(g);
        report[0]=std::string(figure?"Figure 8":lapDirection<0?"Donut CW":"Donut CCW")+
            "  |  Gear "+num(g)+"  |  "+tenths(r)+" m radius  |  "+tenths(elapsedSlide)+" s sliding";
        report[1]=std::string("Initiation: ")+entry;
        report[2]="Entry "+num(entrySpeed*3.6)+" km/h. "+
            (kickRpm>0 ? "Clutch release at "+num(kickRpm)+" rpm, change "+num(kickRise)+" rpm." :
             entryHandTime>0 ? "Handbrake held "+tenths(entryHandTime)+" s before the slide." :
             settledTime>.3 ? "Settled speed "+num(3.6*settledSpeed/settledTime)+" km/h." : "");
        std::string issue="clean", goal="Repeat the same line in the opposite direction.";
        const bool erratic=ringAngleTime>1 && ringAngleVariation/ringAngleTime>.55;
        if(figure) {
            auto part=[&](int i) {
                if(sideTime[i]<=0) return std::string("--");
                return num(std::min(10.,10*std::min(1.,sideArc[i]/5.25)*
                    std::max(0.,1.-sideError[i]/sideTime[i]/r)))+"/10";
            };
            int sw=!movedThroughGate ? 0 : std::max(0,10-4*int(earlyFlip||lateFlip)-
                2*int(gateSpeed>0 && sampledTransitionSpeed<gateSpeed*.7)-2*int(crossovers.issue!=0));
            report[3]="Left loop "+part(0)+"   |   Switch "+num(sw)+"/10   |   Right loop "+part(1);
            report[4]=!movedThroughGate ? "No switch detected yet." :
                "Switch: "+transitionMethod+(earlyFlip?" / early":lateFlip?" / late":" / on time")+
                (gateSpeed>0?" / "+num(100*sampledTransitionSpeed/gateSpeed)+"% speed retained":"");
            report[5]=complete?"Both loops linked in opposite directions." :
                firstSide?"One loop complete. The second loop was incomplete.":"First loop incomplete.";
            report[6]=crossovers.issue ? "Switch "+num(crossovers.issueIndex)+": "+crossovers.advice() :
                sideTime[0] && sideTime[1] ? "Mean radius error: left "+tenths(sideError[0]/sideTime[0])+
                    " m, right "+tenths(sideError[1]/sideTime[1])+" m." : "";
        } else {
            report[3]="Laps "+num(laps)+"   |   Best continuous arc "+num(std::min(360.,bestArc*57.29578))+
                " deg   |   Recoveries "+num(recovered);
            report[4]="Within radius tolerance "+num((1-off)*100)+"% of slide time. "+
                (off>.2 ? (wider>tighter?"Mostly wide.":"Mostly tight.") :
                 erratic ? "Angle varied." : ringAngleTime>1?"Angle steady.":"");
            report[5]=laps>1 ? "Last lap "+tenths(lastLap)+" s. Difference from previous lap "+tenths(lapDiff)+" s." :
                fadedAt && !complete ? "Slide interrupted around "+num(fadedAt*57.296)+" deg into the circle." :
                recovered?"You recovered a shallow slide without breaking the orbit.":
                complete?"Full circle completed.":"A full circle needs one continuous drift.";
            report[6]=spun?"Control: Spin.":lostExit?"Exit: Over-rotation.":alignedExit?"Exit: Controlled rolling unwind.":
                stopped?"Exit: Stopped.":complete?"Exit: Still sliding or not yet settled.":"Exit: Lap incomplete.";
        }
        report[7]=inputs.summary();
        std::string why=pushTime>.3?"The loaded front tire scrubbed as the car ran wide.":
            frontTime>.3 && frontMiss>frontTime*.3?"The fronts often pointed away from the next section.":
            quickReversal?"The drift switched sides twice in quick succession.":
            handbrakeTime>.65?"The handbrake stayed on for "+tenths(handbrakeTime)+" s during the slide.":
            steerSteps>.12?"Rapid steering input for "+tenths(steerSteps)+" s.":
            gasSteps>.12?"Rapid throttle changes for "+tenths(gasSteps)+" s.":
            "The recorded inputs showed no sustained abrupt corrections.";
        if(spun || lostExit) {
            issue=spun?"spin":"exit";why=inputs.event.empty()?"The car rotated past the exit angle.":inputs.event;
            goal=droveTooHard?"Ease the gas as the angle grows. Watch for rotation to slow.":
                lateCatchOnSpin?"Countersteer earlier as the rear starts moving.":
                liftedHard?"Ease off the gas more progressively.":
                whipOnSpin?"Try a smaller flick to start rotation.":"Repeat at a steadier speed and unwind sooner.";
        } else if(!gearOK) {
            issue="gear";why="The established ring calls for gear "+num(g)+".";
            goal="Select gear "+num(g)+" before the rear steps out.";
        } else if(figure && (earlyFlip||lateFlip||crossovers.issue)) {
            issue="switch";why=report[4];
            goal=earlyFlip?"Stay in the first slide to the crossover.":lateFlip?"Start the switch closer to the line.":crossovers.advice();
        } else if(off>=.2) {
            issue=wider>tighter?"wide":"tight";
            if(settledTime>.3 && entryWide>.22 && entrySpeed>1.12*settledSpeed/settledTime)
                goal="Reduce entry speed slightly and aim around the ring.";
            else if(settledTime>.3 && entryTight>.22 && entrySpeed<.88*settledSpeed/settledTime)
                goal="Carry a little more speed into the first quarter.";
            else goal=wider>tighter?"Look farther around the circle and ease back onto the ring.":"Open the arc sooner to follow the painted ring.";
        } else if(!complete) {
            issue="continuity";
            goal=figure?"Finish each loop through the centre gate.":
                earlyCatch?"Let the angle build a little more before the catch.":
                "Maintain the slide through the next quarter of the ring.";
        } else if(!figure && !alignedExit && !stopped) {
            issue="exit";goal="Unwind and roll straight for 0.35 s before reviewing.";
        } else if(inputs.clutches>1 || inputs.pulls) {
            issue="pedals";goal="Repeat with one initiation. Hold the arc with gas and steering.";
        } else if(erratic || quickReversal) {
            issue="angle";goal="Use smaller corrections and hold a steadier angle.";
        } else if(!figure && laps<2) goal="Link two circles at the same pace, then unwind.";
        else if(figure && sideTime[0] && sideTime[1]) {
            const double diff=sideError[0]/sideTime[0]-sideError[1]/sideTime[1];
            if(std::abs(diff)>.08*r) goal=diff>0?"Practise the left loop alone before linking.":"Practise the right loop alone before linking.";
        }
        review(report,key,grade,issue,goal,why,figure?sideAdvice(g):"");
    }

    static double figureRadius(int gear)
    {
        return radiusFirst * (1 << (gear - 1));
    }

    void identifyFigureRing(double x, double y, double dt)
    {
        if (seen & Eight) return;
        if(time-evidenceAt>.14) candidateTime=0;
        evidenceAt=time;
        if (std::abs(x-crossoverX) < 3 && std::abs(y-centerY) < 5)
            enteredCrossoverBeforeLock = true;
        if (std::abs(x-crossoverX) < 5) {
            candidateTime=0;
            return;
        }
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
        // The approach can graze another ring. Require sustained evidence
        // before replacing a provisional choice. Never combine different lobes.
        if(closest==figureGear || candidateTime < (figureGear || closest!=startGear ? .48 : .18)) return;
        if(figureGear) {
            side=firstSide=firstTurn=0;
            previousLobeSample=false;
            pending &= ~(Gear|Lobe|Wide);
            seen &= ~(Gear|Lobe|Wide);
            outside=gearTime=figureAngle=0;
            movedThroughGate=earlyFlip=lateFlip=false;
            gateTime=crossTime=-1;
            slipSide=trackSide=0;
            for(int i=0;i<2;++i) sideArc[i]=sideError[i]=sideTime[i]=0;
            motion=schoolCoaching::SlideResponse{};
        }
        figureGear=closest;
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
        if(side) sideArc[side>0?1:0]=std::max(sideArc[side>0?1:0],std::abs(figureAngle));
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

    void sample(double now, const tCarElt& car,int area=-1)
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
            if (pending & Lap) exitFinished = true;
            finish();
            return;
        }
        const double worldX = car._pos_X, worldY = car._pos_Y;
        const bool inFigure = area!=1 && std::abs(worldX-crossoverX) <= 111 && std::abs(worldY-centerY) <= 60;
        const bool inDonut = area!=2 && radius >= 3 && radius <= 62;
        const double signedSlip = std::atan2(vy, vx);
        const bool activeSlide = speed >= 2 && slip >= .16 && slip < 1.2;
        const double rear = (car._wheelSpinVel(REAR_RGT)*car._wheelRadius(REAR_RGT) +
                            car._wheelSpinVel(REAR_LFT)*car._wheelRadius(REAR_LFT)) * .5 - vx;
        const double clutch = car.priv.schoolClutchInput;
        const double limitRpm = car._enginerpmRedLine > 0 ? car._enginerpmRedLine : car._enginerpmMax;
        const double rpmFraction = limitRpm > 0 ? car._enginerpm/limitRpm : 0;
        if (clutch > .45) {
            if (!clutchWasDown) {clutchPeak = 0;kickBegin=car._enginerpm;}
            clutchWasDown = true;
            clutchPeak = std::max(clutchPeak, rpmFraction);
        } else if (clutchWasDown && clutch < .3) {
            clutchWasDown = false;
            lastKickRise=(car._enginerpm-kickBegin)*9.5493;
            releasedPeak = std::max(clutchPeak, rpmFraction);
            clutchReleaseAt = now;
        }
        if (!running && car._ebrakeCmd) {if(now-handbrakeAt>.4) entryHandTime=0;handbrakeAt=now;entryHandTime+=dt;}
        if (running && !figure && !committed && !spun && !activeSlide && now-lastActive>.65 && elapsedSlide<.65) {
            finish();pending=seen=0;
        }
        if(!running && stopped) lastRest=now;
        if(!running && car.priv.schoolThrottleMapped>.60) lastPower=now;
        if (!running && car.priv.schoolBrakeInput > .15) footbrakeAt = now;
        if (!running) {
            if (!activeSlide || (!inFigure && !inDonut) || stopped) {
                approachSpeed = speed;
                preRear = rear;
                preBrake = car.priv.schoolBrakeInput;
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
                now-clutchReleaseAt<.55 && rear>1.5 ? kick :
                recentPeak >= .5 ? kick :
                now-lastPower<.32 && rear>2 ? "Power start." :
                now-lastPower<.32 && car.priv.schoolThrottleMapped<.12 && speed<approachSpeed ? "Possible lift-off." :
                rear > 2 && car.priv.schoolThrottleMapped > .3 ? "Power start. The rear tires spun faster than the road." :
                rear < -2 && (car.priv.schoolBrakeInput > .1 || preBrake > .1) ? "Brake-type start. The rears slowed before the car rotated." :
                rear < -2 ? "Rear wheel speed dropped. Looks like a slowing-type entry." :
                std::abs(preRear) < 2 ? "The rear stepped out without a big wheel-speed change." :
                "The rear stepped out. The inputs don't point to one clear entry type.";
            // Preserve the displayed report until motion starts a new attempt.
            const int selectedRing = radius < 18.75 ? 1 : radius < 37.5 ? 2 : 3;
            const double carry = approachSpeed;
            const double rpm=recentPeak*limitRpm*9.5493, rise=lastKickRise;
            const double pull=now-handbrakeAt<.4 ? entryHandTime : 0;
            const bool fromRest=now-lastRest<1.3 && speed<6;
            *this = Lesson{};
            standing=fromRest;entryTime=now;
            joinedMidSlide=dt==0;
            entrySpeed = carry>0?carry:speed;
            kickRpm=rpm;kickRise=rise;entryHandTime=pull;
            time = now;
            stopped = false;
            running = true;
            // The two broad capture regions overlap at the outer donut.
            // Resolve the overlap using distance to actual painted paths.
            figure = inFigure;
            if(inFigure && inDonut) {
                double donutError=1e6,figureError=1e6;
                for(int g=1;g<=3;++g) {
                    const double rr=figureRadius(g);
                    donutError=std::min(donutError,std::abs(radius-rr));
                    figureError=std::min(figureError,std::abs(schoolStation::Lesson::magnitude(std::abs(worldX-crossoverX)-rr,worldY-centerY)-rr));
                }
                figure=figureError<donutError;
            }
            ring = selectedRing;
            startGear = car._gear;
            entry = detected;
            previousSteer = car.priv.schoolSteerInput;
            pedalTime = now;
            lastYaw = car._yaw_rate;
            previousGas = car.priv.schoolThrottleMapped;
            previousRear = rear;
            wasHandbrake = car._ebrakeCmd != 0;
            catchStart = now;
        }
        if (!figure && !committed && activeSlide) {
            const double tangent=(x*(vx*std::sin(car._yaw)+vy*std::cos(car._yaw))-
                y*(vx*std::cos(car._yaw)-vy*std::sin(car._yaw)))/std::max(1.,radius*speed);
            const int candidate=radius<18.75?1:radius<37.5?2:3;
            const int sg=car._gear;
            const int desired=sg>=1 && sg<=3 && std::abs(radius-figureRadius(sg))<figureRadius(sg)*.25 ? sg:candidate;
            if(desired!=ring || (sg==desired && startGear!=sg)) {
                ring=desired;startGear=sg;confidence=0;
                orbit=false;angle=bestArc=gap=gearTime=wideTime=0;
                outside=tighter=wider=elapsedSlide=0;pending=seen=0;
                frontMiss=frontTime=pushTime=settledTime=settledSpeed=0;
                entryWide=entryTight=0;lapStart=-1;
            }
            if(std::abs(tangent)>.6 && std::abs(radius-figureRadius(ring))<figureRadius(ring)*.28)
                confidence+=dt;
            else confidence=0;
            if(confidence>=.65 || bestArc>=1.57) committed=true;
        }
        if(activeSlide) lastActive=now;
        inputs.sample(now,dt,car,signedSlip,speed,elapsedSlide>.35);
        if (dt > .006 && now - pedalTime > .15 && speed > 2) {
            if (std::abs(car.priv.schoolSteerInput-previousSteer)/dt > 3.5) steerSteps += dt;
            if (std::abs(car.priv.schoolThrottleMapped-previousGas)/dt > 3.0) gasSteps += dt;
        }
        previousSteer = car.priv.schoolSteerInput;
        if (elapsedSlide > .35 && speed > 2 && car._ebrakeCmd) {
            if (!wasHandbrake) ++handbrakeCorrections;
            handbrakeTime += dt;
        }
        wasHandbrake = car._ebrakeCmd != 0;
        if (activeSlide && figure && inFigure) identifyFigureRing(worldX,worldY,dt);
        if(activeSlide && !spun) {
            if(now-entryTime<.7) {peakRear=std::max(peakRear,rear);earlySlip=std::max(earlySlip,slip);}
            if(now-entryTime>.18 && now-entryTime<1.6) {
                gasTime+=dt;
                if(car.priv.schoolThrottleMapped>.86) highGasTime+=dt;
            }
        }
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
            if(!figure || std::abs(worldX-crossoverX)>5)
                motion.observe(now,signedSlip,car._yaw_rate,measuredRadius-target,
                    .5*(car.priv.wheel[FRNT_RGT].relPos.az+car.priv.wheel[FRNT_LFT].relPos.az),car.priv.schoolSteerInput);
            if(entryAngle<0 && ratio>1 && elapsedSlide<.65){
                entryAngle=std::atan2(std::abs(radial),std::abs(turn))*180/pi;
                entryOffset=(measuredRadius-target)/target;
                initialTurn=radial/ratio;initialMeasured=true;
            }
            if(figure && std::abs(worldX-crossoverX)>3) {
                int k=worldX<crossoverX?0:1;
                sideError[k]+=dt*std::abs(measuredRadius-target);
                sideTime[k]+=dt;
            }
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
                    transitionMethod=inputs.method(now);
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
                if(firstCatch<0)firstCatch=now-entryTime;
                caught = true;
                if (now-catchStart < .16 && slip < .30) earlyCatch = true;
            }
            const bool buildingYaw = dt > .005 && std::abs(car._yaw_rate)-std::abs(lastYaw) > .8*dt;
            if (!caught && now-catchStart > .22 && frontTravelError > .34 && buildingYaw)
                {lastLateCatch=now;if(firstCatch<0 && now-entryTime<1.)firstLate=true;}
            if (buildingYaw && std::abs(car._yaw_rate) > 1.3 && std::abs(rear) < 2.5)
                whipAt = now;
        }
        if (!spun && rear > std::max(4.0,std::abs(vx)*.5) &&
            (car.priv.schoolThrottleMapped > .55 || rear-previousRear > .5)) powerSurgeAt = now;
        previousRear = rear;
        if (elapsedSlide > .3 && speed > 2.5 && slip > 1.35 && std::abs(car._yaw_rate) > .5) {
            if (!spun) {
                spunAtBreak=now-entryTime<1.35;
                inputs.spinWindow(now);
                inputs.capture(now);
                droveTooHard = now-powerSurgeAt < .5;
                liftedHard = now-liftAt < .5;
                lateCatchOnSpin = now-lastLateCatch < .55;
                whipOnSpin = now-whipAt < .55 && !droveTooHard;
            }
            spun = true;
            queue(Wide);
        }
        if (!spun && previousGas - car.priv.schoolThrottleMapped > .22) liftAt = now;
        lastYaw = car._yaw_rate;
        previousGas = car.priv.schoolThrottleMapped;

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
            if (!alignedExit && speed >= 2.0 && slip > 1.2) { lostExit = true; inputs.capture(now); }
            if(alignedExit && activeSlide) {alignedExit=false; alignedTime=0;}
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
        if (orbit && speed>=2 && car._gear==ring && slip>=.09 && slip<.16 &&
            std::abs(radius-targetRadius)<=targetRadius*.32 && (gap+=dt)<=.25) {
            bearing=std::atan2(y,x);
            return;
        }
        if (!sliding || car._gear != ring) {
            if(orbit && std::abs(angle)>.35) {
                fadedAt=std::abs(angle);
                lostAngle=slip<.16 && speed>=2 && car._gear==ring;
                heldPower=car.priv.schoolThrottleMapped>.86;
            }
            gap=0;lapStart=-1;
            orbit = false;
            angle = wideTime = 0;
            return;
        }
        if(gap>0 && orbit) { ++recovered; bearing=std::atan2(y,x); }
        gap=0;
        wideTime = radius > targetRadius * 1.28 ? wideTime + dt : 0;
        if (wideTime >= .8) queue(Wide);

        const double next = std::atan2(y, x);
        const bool onRing = std::abs(radius - targetRadius) <= targetRadius * .32;
        if (onRing && orbit) angle += std::remainder(next - bearing, 2 * pi);
        if (!onRing) {angle=0;lapStart=-1;}
        if(onRing && lapStart<0) lapStart=now;
        bestArc=std::max(bestArc,std::abs(angle));
        if (std::abs(angle) >= 2 * pi) {
            lapDirection = angle < 0 ? -1 : 1;
            if (exitFinished) {
                alignedTime = 0;
                alignedExit = lostExit = exitFinished = false;
            }
            queue(Lap);
            const double duration=now-lapStart;
            if(laps) lapDiff=std::abs(duration-lastLap);
            else firstLap=duration;
            lastLap=duration;lapStart=now;
            ++laps;committed=true;
            orbit=true;bearing=next;
            angle=std::remainder(angle,2*pi);
            return;
        }
        orbit = onRing;
        bearing = next;
    }

};

}
#include "school_instructor.h"
#include "school_focus.h"
namespace schoolDonut {
#ifndef SCHOOL_STATION_TEST
static schoolDemo::IntroPass introPass;
static Lesson lesson;
static schoolStation::Lesson station;
static bool enabled = false, available = false;
static int toggleButton = -1;
static bool eyeActive=false;
static Debrief feedback;
static ReviewMemory memory;
static bool shownCue = false;


static void toggle(void*)
{
    if (!available || eyeActive) return;
    const auto step=coachTap(enabled,lesson.note!=nullptr);
    if(step==Tap::Clear) {
        lesson.note=nullptr;feedback=Debrief{};shownCue=false;
        enabled=false;return;
    }
    if (step==Tap::Review) {
        if (station.finish(lesson.report)) session.result(lesson.report[0],lesson.report[8]);
        else lesson.finish();

        enabled = false;
        if (!lesson.report[0].empty()) {
            feedback=assess(lesson,station);
            focus(feedback,lesson,station,memory);
            if(session.failed) feedback.data[7]="Log save failed";
        } else if(introPass.visited){
            feedback=Debrief{};
            feedback.name="Practice";feedback.score="Unscored - Four Parts";
            feedback.setup=introPass.visited&1?"You came through Setup.":"Start on the blue approach.";
            feedback.start=introPass.best>=.45?"You got the rear sliding.":"Try breaking traction on the cyan strip.";
            feedback.balance=introPass.best>=.45?"You held a slide on the painted course.":"Look through the bend as you catch the rear.";
            feedback.exit=introPass.visited&8?"You reached the yellow exit.":"Aim to unwind onto the yellow exit.";
            feedback.question="Where did you feel the rear step out?";
            feedback.next="Park on a colour to watch that part in slow motion.";
        } else {
            feedback=Debrief{};
            feedback.name="Practice";feedback.score="Unscored - no slide recorded";
            feedback.setup="Start beside the cone or enter a marked lane.";
            feedback.start="I could not see a clear traction break.";
            feedback.balance="No sustained slide to review yet.";
            feedback.exit="No drift to finish yet.";
            feedback.question="Did you feel the rear tyres break loose?";
            feedback.next="Try one deliberate start with Coach on.";
        }
        if(session.file.is_open()) {
            session.file<<"# focus  "<<feedback.phase<<" | "<<feedback.reason<<" | "<<feedback.progress<<std::endl;
            session.file<<"# instructor  "<<feedback.name<<" | "<<feedback.setup<<" | "<<feedback.start
                <<" | "<<feedback.balance<<" | "<<feedback.exit<<" | "<<feedback.question<<" | "<<feedback.next<<std::endl;
            if(!session.file)session.failed=true;
        }
        session.close();
        if(session.failed)feedback.data[7]="Log save failed";
        lesson.note="review";
    } else {
        introPass=schoolDemo::IntroPass{};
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
        introPass.sample(time,car._pos_X,car._pos_Y,car._speed_x,car._speed_y);
        using Kind=schoolStation::Lesson::Kind;
        tCarElt view=car;
        auto place=[&](int area){
            auto p=schoolCampus::local(area,car._pos_X,car._pos_Y,car._yaw);
            view._pos_X=p.x;view._pos_Y=p.y;view._yaw=p.h;
        };
        bool lane=station.kind==Kind::Manji || (station.kind==Kind::None && car._pos_Y>280);
        place(lane?schoolCampus::Manji:schoolCampus::Corner);
        station.sample(time,view,lane?3:4);
        if(station.kind==Kind::None){
            int area=lesson.running?(lesson.figure?schoolCampus::Eight:schoolCampus::Donut):
                schoolCampus::circles(car._pos_X,car._pos_Y);
            place(area);
            lesson.sample(time,view,area);
        }
    }
    else lesson.stopped = car._speed_x*car._speed_x + car._speed_y*car._speed_y < .49;
}

static void refresh(void* screen)
{

    // Keep a mouse target. The HUD draws its caption over a solid backing.
    GfuiVisibilitySet(screen,toggleButton,available && !eyeActive ? GFUI_VISIBLE : GFUI_INVISIBLE);
    shownCue=available && enabled &&
        (station.kind==schoolStation::Lesson::Kind::None ? lesson.pending!=0 : station.ready());
}
static void init(void* screen)
{
    memory=ReviewMemory{};
    session.close();
    lesson = Lesson{};
    station = schoolStation::Lesson{};
    available = false;
    enabled = false;
    toggleButton = GfuiButtonCreate(screen, " ", GFUI_FONT_MEDIUM_C,
                                    411, 401, 215, GFUI_ALIGN_HC, GFUI_MOUSE_UP,
                                    nullptr, toggle, nullptr, nullptr, nullptr);
    GfuiVisibilitySet(screen, toggleButton, GFUI_INVISIBLE);
    shownCue = false;
    eyeActive=false;
}
#endif
}
