#pragma once
#include <deque>
#include <map>

namespace schoolDonut {
// One short, independent history per exercise, marked gear and direction.
// Nothing here changes the grade, the personal best or the medal streak.
struct ReviewMemory {
    struct Attempt { std::string issue; int beats; double arc; };
    std::map<std::string,std::deque<Attempt>> recent;
};

inline void focus(Debrief& b,const Lesson& d,const schoolStation::Lesson& s,ReviewMemory& memory) {
    using Kind=schoolStation::Lesson::Kind;
    const bool pad=s.kind==Kind::None, corner=s.kind==Kind::Corner;
    const bool eight=pad && d.figure;
    if(b.score.find("Unscored")==0) {
        if(eight && !d.figureGear) {
            b.name="Figure 8";
            b.setup="I couldn't tell which pair of rings you chose.";
            b.start="I saw the slide begin.";
            b.balance="I need a clearer arc to judge the line.";
            b.exit="Your streak stays as it was.";
            b.question="";
            b.next="Try another run from the centre on one pair of rings.";
        }
        return;
    }
    const int gear=pad?(eight?d.figureGear:d.ring):s.gear;
    int dir=pad?(eight?d.firstTurn:d.lapDirection):(corner?s.direction:s.manjiDirection);
    const auto key=std::string(pad?(eight?"eight":"donut"):corner?"corner":"manji")
        +std::to_string(gear)+"/"+std::to_string(dir);
    auto& recent=memory.recent[key];
    const auto& motion=pad?d.motion:s.motion;
    auto mark=[&](int phase,const char* why,const char* ask,const char* cue){
        b.phase=phase;
        b.reason=why;
        if(*ask) b.question=ask;
        if(*cue) b.next=cue;
    };
    if(b.perfect) {
        b.question.clear();
    } else if(pad && d.spun) {
        if(d.spunAtBreak) {
            if(d.peakRear>5 && d.earlySlip>.75 && std::string(d.entry).find("lutch kick")!=std::string::npos)
                mark(1,"Spin on the kick","How much kick would just free the rear?","Try a softer kick from the same starting point.");
            else mark(1,"Spin on the break","When did you feel the rear first move?","Start the catch as the rear steps out.");
        } else mark(2,"Spin during the slide","","");
    } else if(!pad && (s.spin || s.overRotated || s.offLineTime>.25 || s.coneHit)) {
        if(s.spin || s.overRotated)
            mark(2,s.spin?"Spin":"Over-rotation","When did the rear start to pass you?","Catch the rear earlier, then relax your hands.");
        else if(s.offLineTime>.25)
            mark(2,"Left the course","Where did you start running out of room?",corner?"Leave more room on the outside as you turn in.":"Make the first wave narrower to leave room for the return.");
        else mark(2,"Cone contact","Where was the rear as you passed the cone?","Leave a little more room for the tail to swing.");
    } else if(pad && d.lostExit) mark(3,"Lost control on exit","","");
    else if(!pad && s.cornerLostDrift) mark(2,"Grip before the exit","When did you feel the rear take grip?","Carry the slide past the apex before you unwind.");
    else if(!pad && s.lostLink) mark(corner?3:2,"Broken link","Did you feel the weight come back across?","Time the next squeeze of gas with that swing.");
    else if((pad && (d.startGear!=gear || (d.pending&Gear))) || (!pad && s.wrongGearTime>.25))
        mark(0,"Gear did not match","Which gear was marked on your line?","Select the marked gear before the break and hold it.");
    else if(!pad && (!s.initiated || (!corner && s.firstSlideAt>schoolStation::firstCone)))
        mark(1,!s.initiated?"No drift established":"Late first slide","Where did you want the rear to step out?",corner?"Set the slide as you turn in.":"Break traction before the first cone.");
    else if(eight && (d.earlyFlip || d.lateFlip || (!d.movedThroughGate && (d.seen&Lobe))))
        mark(3,d.earlyFlip?"Early switch":d.lateFlip?"Late switch":"Missed crossover","","");
    else if(pad && !eight && !(d.pending&Lap) && d.lostAngle) {
        b.balance=d.heldPower?"You had the gas down as you started to lose angle.":"You started to lose angle partway around the ring.";
        mark(2,"Grip broke the lap",d.heldPower?"How much countersteer were you still holding?":"When did the rear start to grip?",
            d.heldPower?"Try easing a little countersteer out as the angle fades.":"Try a small squeeze of gas just as the rear settles.");
    } else if(pad && d.outside>=.2*d.elapsedSlide)
        mark(2,"Too far off the ring","Where did your arc leave the paint?","Follow the painted arc and ease in a smaller correction.");
    else if(pad && !(d.pending&(eight?Eight:Lap)))
        mark(2,eight?((d.seen&Lobe)?"Second loop unfinished":"First loop unfinished"):"Circle unfinished",
            eight?"Where did you lose the arc?":"Where did the circle start to change?",
            eight?"Carry each loop back to the centre before switching.":"Hold the slide past your starting point before you unwind.");
    else if(pad && !eight && !d.stopped && !d.alignedExit)
        mark(3,"Exit still sideways","Was the rear settled when you finished?","Let the steering unwind as grip returns.");
    else if(pad) mark(2,"Drifted off the line","Where did the radius start to change?","Trace the painted arc with smaller changes after the catch.");
    else if(!corner && s.missedCone) mark(2,"Missed a cone","Where did you start the return swing?","Start the next swing between the cones.");
    else if(!s.complete || !s.cleanExit) mark(3,!s.complete?"Finish gate missed":"Unsettled finish","How much space did you leave to straighten?","Unwind into grip and cross the exit gate.");
    else if(corner && s.uneven) mark(2,"Uneven slide","When did the car start to rock?","Let the car settle after the catch.");
    else if(corner && s.shortArc) mark(2,"Part of the bend lacked drift","Where did you feel the rear take grip?","Carry the slide from turn-in right through the bend.");
    else if(corner) mark(2,"Missed the guide line","Where was the apex as you turned in?","Bring the car closer to the painted guide through the bend.");
    else if(s.linkedCones<7)
        mark(2,"Incomplete catches","Had you caught the new drift by the next cone?","Let the weight swing back, then catch the rear as it comes across.");
    else if(s.waveCount<7 || (s.timeCount>=7 && s.linkedCones==9 && s.waveCount<9)) {
        b.balance="Some waves reached farther out than others.";
        mark(2,"Uneven width","Did you carry the same momentum to both sides?","Try matching how far you swing past each cone.");
    } else if(s.timeCount<7) {
        b.balance="You kept a consistent width on most of the swings.";
        if(s.lateGaps>s.earlyGaps)
            mark(2,"Transition timing","Did you feel the old slide hang on too long?","Ease off a little earlier. Feed the gas back in as the rear swings across.");
        else if(s.earlyGaps>s.lateGaps)
            mark(2,"Transition timing","Were you already changing direction before halfway?","Carry the old slide a little longer before you ease off.");
        else
            mark(2,"Transition timing","Where did you feel the car change direction?","Look to the next cone. Try to feel the car swing through neutral halfway there.");
    } else {
        b.balance="Your waves followed a steady rhythm.";
        if(s.firstProblemCone==9)
            mark(2,"Last wave","Did you feel the rear settle before the last cone?","Carry the slide past cone nine, then ease back into grip.");
        else
        mark(2,"Catch at a cone","Was the rear still coming across at the cone?","Catch the new slide before you pass the next cone.");
    }

    // Suggest a vision experiment only when the body repeatedly changes course.
    // We cannot see the driver's eyes. Never override a specific failure cue.
    if(!b.perfect && b.phase==2 && motion.beats>=2 && (pad || corner) && !d.spun && !s.spin &&
       !s.overRotated && !d.lostAngle && !s.cornerLostDrift && s.offLineTime<=.25) {
        b.balance="The car rocked back and forth after the catch.";
        b.question="Were you watching the car or the line ahead?";
        b.next="Look further ahead of the car along the painted line. Keep your hands soft after the catch.";
        if(motion.steeringBeats>=2){
            b.balance="The car rocked as you worked the steering after the catch.";
            b.question="Could you feel the front tyres respond before you corrected again?";
            b.next="Look further ahead of the car. Try one soft correction and let the car settle.";
        }
    }
    if(!recent.empty() && !b.perfect) {
        const auto& last=recent.back();
        if(pad && !eight && d.bestArc>last.arc+.55)
            b.progress="You held a longer arc.";
        else if(last.beats>=2 && motion.beats<last.beats && pad && d.bestArc>=last.arc)
            b.progress="A steadier arc this time.";
        else if(last.issue==b.reason && recent.size()>=2 && recent[recent.size()-2].issue==b.reason)
            b.progress="Same snag in three runs.";
        else if(last.issue=="Gear did not match" && (pad?(d.startGear==gear && !(d.pending&Gear)):s.wrongGearTime<=.25))
            b.progress="You fixed the gear choice.";
    }
    recent.push_back(ReviewMemory::Attempt{b.reason,motion.beats,d.bestArc});
    if(recent.size()>5) recent.pop_front();
}
}
