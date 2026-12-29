#pragma once
// Kept independent of the renderer so the same assessment runs in the test suite.
namespace schoolDonut {
enum class Tap { Start,Review,Clear };
inline Tap coachTap(bool enabled,bool reviewing){
    return enabled?Tap::Review:reviewing?Tap::Clear:Tap::Start;
}
struct Debrief {
    bool perfect=false;
    int phase=-1;
    std::string reason,progress;
    std::string question;
    std::string name,score,setup,start,balance,exit,next;
    std::array<std::string,8> data{};
};
inline std::string methodName(const std::string& clue) {
    auto has=[&](const char* s){return clue.find(s)!=std::string::npos;};
    if(has("unclear")||has("attempt"))return "The break was unclear. Repeat the same setup.";
    if(has("Handbrake")||has("handbrake"))return "Decel - handbrake. The rear came around.";
    if(has("Foot brake")||has("brake entry")||has("Brake-type"))return "Decel - foot brake. The rear stepped out.";
    if(has("Clutch kick")||has("clutch kick"))return "Accel - clutch kick. The rear broke loose.";
    if(has("Power start")||has("power entry"))return "Accel - power over. The rear spun up.";
    if(has("lift-off"))return "Decel - lift off. The rear rotated.";
    if(has("flick"))return "Weight transfer - a flick started the slide.";
    if(has("slowing-type"))return "Decel likely. The rear wheels slowed.";
    return "The rear stepped out. The cause is unclear.";
}
// The grade is already decided. Keep numerical evidence in the data column.
// For a correction, connect the question and the next cue to the same event.
// Later branches can overwrite earlier wording. Check the final debrief for
// this exercise, especially the early return for a perfect attempt.
inline Debrief assess(const Lesson& d,const schoolStation::Lesson& s) {
    using schoolReview::num;
    using schoolReview::tenths;
    Debrief b;
    b.score=d.report[8];
    const bool pad=s.kind==schoolStation::Lesson::Kind::None;
    const auto& in=pad?d.inputs:s.inputs;
    const double pace=pad?d.entrySpeed:s.entryPace;
    const double angle=pad?d.entryAngle:s.entryAngle;
    b.data[0]=pace>0?"Entry  "+num(pace*3.6)+" km/h":"Entry  --";
    b.data[1]=angle>=0?"Line offset  "+num(angle)+" deg":"Line offset  --";
    b.data[2]="Slide  "+tenths(pad?d.elapsedSlide:s.slideTime)+" s";
    b.data[3]="Brake  "+tenths(in.braking)+" s";
    b.data[4]="Mid-slide pulls  "+num(in.pulls);
    b.data[5]="Clutch taps  "+num(in.clutches);
    if(pad){
        const bool eight=d.figure, done=(d.pending&(eight?Eight:Lap))!=0;
        const bool wide=d.wider>d.tighter;
        const bool off=d.elapsedSlide>0 && d.outside>=.2*d.elapsedSlide;
        const bool fast=d.settledTime>.3 && d.entryWide>.22 && pace>1.12*d.settledSpeed/d.settledTime;
        const bool slow=d.settledTime>.3 && d.entryTight>.22 && pace<.88*d.settledSpeed/d.settledTime;
        const bool rough=d.motion.beats>=2;
        b.name=eight?"Figure 8":"Donut";
        b.data[6]=eight?"Left arc  "+num(d.sideArc[0]*57.296)+" deg":"Laps  "+num(d.laps);
        b.data[7]=eight?"Right arc  "+num(d.sideArc[1]*57.296)+" deg":"On ring  "+num(100*(1-d.outside/std::max(.001,d.elapsedSlide)))+"%";
        if(d.kickRpm>0)b.data[3]="Release  "+num(d.kickRpm)+" rpm";
        if(d.entryHandTime>0)b.data[3]="Handbrake  "+tenths(d.entryHandTime)+" s";
        b.setup=fast?"You carried speed wide of the ring.":slow?"You lost pace and tucked inside the ring.":
            angle>32?"You cut across the ring as you turned in.":angle<0?"Set up beside the cone at a steady pace.":
            d.entryWide>.22?"Your momentum carried you outwards.":d.entryTight>.22?"Your line tightened as you turned in.":
            d.elapsedSlide>.75?"You brought the car around the ring.":"There was little time to settle on the ring.";
        b.start=methodName(d.entry);
        b.exit=d.spun?"The spin cut the slide short.":d.lostExit?"The rear kept coming around as you unwound.":
           eight?(d.earlyFlip?"You switched before the middle.":d.lateFlip?"You held the old slide past the gate.":
           done?"You joined both loops through the middle.":d.movedThroughGate?"You switched but lost the next loop.":"The loops did not connect."):
           d.alignedExit?"You eased back into straight-line grip.":d.stopped?"You brought the car to a stop.":
           done?"You were still sideways at review.":"The circle ended before a full lap.";
        if(d.spun){
            b.balance=d.lateCatchOnSpin?"The rear got ahead of your countersteer.":d.liftedHard?"You came off the gas sharply before the spin.":
                d.droveTooHard?"Wheelspin built just before you spun.":"The car rotated past your catch.";
            b.next=d.lateCatchOnSpin?"Catch the rear sooner, then soften your hands.":d.liftedHard?"Ease out of the gas instead of snapping it shut.":
                d.droveTooHard?"As the rear steps out, soften the throttle.":"Try a gentler break and catch a smaller angle.";
        } else if(d.lostExit){
            b.balance="The slide got away during the unwind.";
            b.next="Ease off the gas as you open the steering.";
        } else if(d.elapsedSlide<.45){
            b.balance="The slide ended before it could settle.";
            b.next="Catch the slide and hold a little throttle.";
        } else if(d.pushTime>.3){
            b.balance="The front tyres scrubbed instead of turning.";
            b.next="Open the steering a touch to let them bite.";
        } else if(eight && (d.earlyFlip||d.lateFlip||d.crossovers.issue)){
            b.balance=d.quickReversal?"You had to catch the car twice.":"The rhythm broke between the loops.";
            b.next=d.earlyFlip?"Stay with the first arc until the gate.":d.lateFlip?"Look to the next cone before the gate.":"Let the wheel unwind through the middle.";
        } else if(off){
            b.balance=wide?"Your circle opened away from the cone.":"You pulled in too close to the cone.";
            b.next=fast?"Bring less speed into the same turn-in point.":slow?"Carry a little more pace into the first arc.":
                wide?"Look around the cone and aim back at the ring.":"Open your steering a little to widen the arc.";
        } else if(rough && (in.pulls || in.clutches>1)){
            b.balance="You kept restarting the slide mid-turn.";
            b.next="After the break, balance it with small gas changes.";
        } else if(rough){
            b.balance="The car rocked back and forth on the arc.";
            b.next="After the catch, let the car settle between corrections.";
        } else if(!done){
            b.balance=d.earlyCatch?"You caught it before the angle could build.":d.fadedAt?"The rear hooked up partway around.":"You started a slide but lost the rhythm.";
            b.next=d.earlyCatch?"Wait for the rear to move before you catch it.":eight?"Finish one steady loop before switching sides.":"Feed in gas as you feel the rear grip again.";
        } else {
            b.balance=d.recovered?"Nice recovery. You saved the slide.":eight?"You carried the slide onto both sides.":"You held the car around the full circle.";
            b.next=eight?"Try linking the loops with the same rhythm.":!d.alignedExit&&!d.stopped?"Open your hands as the rear settles into grip.":
                d.laps<2?"Keep the same circle going for another lap.":"Try matching that circle in the other direction.";
        }
        if(!d.spun&&!d.lostExit && (d.pending&Gear))b.next="Match the marked gear before you turn in.";
        if(eight&&!d.figureGear&&!d.spun)b.next="Follow one painted loop before crossing over.";
    } else {
        const bool corner=s.kind==schoolStation::Lesson::Kind::Corner;
        b.name=corner?"Full Corner":"Manji";
        b.setup=angle<0?"Build a steady approach along the lane.":angle>22?"Your momentum took you across the lane.":
            s.paceChange>2?"You were still building speed at turn-in.":s.paceChange< -2?"You shed speed on the way into the slide.":"You carried a steady line into the slide.";
        b.start=!s.initiated?"The rear never broke traction.":methodName(s.entryStyle);
        if(!corner && s.initiated && s.entryStyle.find("unclear")!=std::string::npos)
            b.start=s.firstSlideAt<=schoolTraining::firstCone?"You had the rear sliding by the first cone.":"The rear came around after the first cone.";
        b.data[6]=corner?"Line error  "+tenths(s.lineError/std::max(.001,s.lineTime))+" m":"Linked  "+num(s.linkedCones)+"/9";
        b.data[7]=corner?"Exit  "+(s.complete?num(s.exitSpeed*3.6)+" km/h":std::string("--")):"On time  "+num(s.timeCount)+"/8";
        b.exit=s.spin||s.overRotated?"The rotation interrupted your exit.":s.coneHit?"Cone contact broke the run.":s.lostLink?"You straightened between waves.":
            !s.complete?"You did not reach the finish.":s.cleanExit?"You settled back into grip at the finish.":"You crossed the finish still sideways.";
        if(s.spin||s.overRotated){
            const bool power=s.spinHint.find("surged")!=std::string::npos;
            b.balance=power?"Wheelspin surged as the rear came around.":"The rear swung past the angle you could hold.";
            b.next=power?"Soften the gas as the car starts to rotate.":"Catch a smaller angle before adding throttle.";
        } else if(s.offLineTime>.25 || s.coneHit){
            b.balance=s.coneHit?"You clipped a cone with the car.":"Your line carried you outside the lane.";
            b.next=corner?"Look through the apex and leave room to exit.":"Narrow each wave and leave room for the rear.";
        } else if(!s.initiated){
            b.balance="There was no slide to balance yet.";
            b.next="Practise one clean traction break on the pad.";
        } else if(corner){
            bool late=s.firstSlideAt>18,early=s.firstSlideAt<-.3;
            b.balance=s.cornerLostDrift?"The rear gripped up before the exit.":s.frontPush>.3?"The front washed wide on the arc.":
                s.wobbleInput==1?"The angle bobbled after a pedal change.":s.wobbleInput==2?"The car wobbled after a steering correction.":
                late?"The slide began well into the bend.":early?"The slide began well before turn-in.":s.cleanExit?"You carried the slide through the bend.":"The corner still needs a settled finish.";
            b.next=s.cornerLostDrift?"Feed in gas as the rear starts to grip.":s.frontPush>.3?"Unwind a little to let the front tyres bite.":
                s.wobbleInput==1?"Roll onto the gas more gradually.":s.wobbleInput==2?"Make a smaller steering correction.":
                late?"Start the break just before the bend.":early?"Carry your approach closer to turn-in.":s.cleanExit?"Match that line in the opposite direction.":"Ease out of angle as the road opens.";
        } else {
            bool late=s.lateGaps>s.earlyGaps;
            b.balance=s.lostLink?"The rear hooked up between slides.":late?"You held the old slide too long.":s.earlyGaps?"You changed sides before the midpoint.":
                s.linkedCones>=7?"You kept a rhythm from side to side.":"The waves still need a steadier rhythm.";
            b.next=s.lostLink?(s.linkBrake?"Release the brake as you cross the middle.":s.linkLift?"Feed the gas back in as you change sides.":"Start the next arc as you pass the midpoint."):late?"Look across sooner and release the old angle.":
                s.earlyGaps?"Hold each arc closer to the midpoint.":!s.cleanExit?"Let the last wave unwind into a straight exit.":"Repeat that rhythm in the opposite direction.";
        }
    }
    if(pad && d.joinedMidSlide){
        b.setup="I joined after the slide had started.";
        b.start="Turn Coach on before the break next time.";
        b.data[0]="Entry  --";b.data[1]="Line offset  --";
    }
    if(pad?d.spun:s.spin){
        if(in.atLock){
            b.balance="You ran out of steering as angle built.";
            b.next=in.powerAtLock?"Ease the gas before you reach full lock.":"Start with less angle to keep steering in reserve.";
        }else if(in.delayed){
            b.balance="The wheel stayed centred as angle built.";
            b.next="Begin the catch as soon as the rear steps out.";
        }
    }
    // A completed task takes precedence over style preferences and practice suggestions.
    b.perfect=b.score=="10" || b.score.find("10/10")==0;
    const bool corner=s.kind==schoolStation::Lesson::Kind::Corner;
    const bool spin=pad?d.spun:s.spin;
    const std::string style=pad?std::string(d.entry):s.entryStyle;
    const bool kick=style.find("Clutch kick")!=std::string::npos || style.find("clutch kick")!=std::string::npos;
    const bool pull=style.find("Handbrake")!=std::string::npos || style.find("handbrake")!=std::string::npos;
    const bool power=style.find("Power start")!=std::string::npos || style.find("power entry")!=std::string::npos;
    const bool firm=d.ringAngleTime>.8 && d.ringAngleVariation/d.ringAngleTime<.48 && d.gasSteps<.15;
    if(b.perfect){
        b.setup=pad?(d.standing?"That standing start set up the circle nicely.":"You brought the right momentum into the arc."):
            corner?"You gave yourself room to carry the bend.":"Your approach set up a good rhythm.";
        b.start=kick?"Your clutch kick worked. You caught the slide.":pull?"Your handbrake entry flowed into the slide.":
            power?"Power over worked. You settled the rear nicely.":"You got the car sideways and held it there.";
        b.balance=pad?(d.figure?"You balanced both loops and caught the change.":firm?"Lovely throttle control. The car stayed settled.":"You balanced throttle and steering all the way around."):
            corner?"You held your line through the bend.":"You kept the momentum from one wave to the next.";
        b.exit=pad?(d.figure?"You fed one drift straight into the next.":d.alignedExit?"You unwound into grip smoothly.":d.stopped?"You finished the circle and brought it to a stop.":"You carried the arc all the way around."):
            corner?"You let the car settle as the road opened up.":"You caught the last wave and came back to grip.";
        b.next=pad?(d.figure?"Beautiful link. Both circles belonged together.":"That's the balance we're looking for."):corner?"Great work from turn-in to exit.":"Excellent timing through the whole run.";
        if(pad && d.joinedMidSlide){b.setup="I joined you mid-slide.";b.start="You were already sideways when I joined.";}
        return b;
    }
    if(pad && !d.joinedMidSlide){
        if(d.standing)b.setup=d.figure?"You started the first loop from rest.":"You started from rest. That's fine for a donut.";
        else if(d.initialMeasured && d.entryAngle>32)b.setup=d.initialTurn>0?"Your approach carried you across the ring to the outside.":"You aimed across the ring toward the cone.";
        else if(d.initialMeasured && std::abs(d.entryOffset)>.20)
            b.setup=d.entryOffset>0?"You started wide of the painted arc.":"You started inside the painted arc.";
        else if(d.settledTime>.35 && pace>0){
            double hold=d.settledSpeed/d.settledTime;
            b.setup=pace>1.15*hold?"You rolled in faster than the pace you settled at.":pace<.85*hold?"You gained pace once the rear stepped out.":"Your entry pace carried nicely into the circle.";
        }
        if(d.spunAtBreak && kick && d.peakRear>5 && d.earlySlip>.75){
            b.start="Wheelspin jumped after your clutch kick.";
            b.question="How much kick would just break the rear loose?";
            b.next="Try a softer kick from the same starting point.";
        }else if(d.firstLate){
            if(kick||power||pull)b.start=std::string(kick?"Clutch kick":pull?"Handbrake":"Power over")+" worked. The catch came late.";
            b.question="When did you first feel the rear start to swing?";
            b.next="Start countersteering as you feel that first swing.";
        }else if(d.firstCatch>=0 && d.firstCatch<.5 && d.elapsedSlide>.6 && !d.spunAtBreak){
            if(pull||power||kick)b.start=std::string(kick?"Clutch kick":pull?"Handbrake":"Power over")+" worked. Nice quick catch.";
            else b.start="You caught the rear quickly as it stepped out.";
        }
        if(pull && !spin && d.entryHandTime>0 && d.entryHandTime<.28 && d.entryWide>.22 && d.settledTime>.3 && pace>1.12*d.settledSpeed/d.settledTime){
            b.question="Did that quick pull take enough speed off?";
            b.next="Try holding the handbrake a little longer, then release.";
        }
    }
    if(spin){
        if(in.atLock){
            b.balance="You were already using nearly all your countersteer.";
            b.question="What could you change before you run out of lock?";
            b.next=in.powerAtLock?"Soften the throttle before you reach full lock.":"Build less angle so you have steering left to catch it.";
        }else if(in.delayed || (pad && d.lateCatchOnSpin)){
            b.balance="The rear got ahead of your countersteer.";
            b.question="Could you feel the rear move before your hands did?";
            b.next="Start the catch as the rear begins to swing.";
        }else if(b.question.empty()){
            b.question=pad && d.liftedHard?"What did the rear do when you lifted?":pad && d.droveTooHard?"When did wheelspin start to build?":"Where did you first feel the angle run away?";
        }
    }else if(pad){
        if(d.lostExit){b.question="Were you still holding angle as grip came back?";b.next="Let the wheel unwind as the rear settles.";}
        else if(d.figure){
            b.question=d.earlyFlip?"Could you hold the first slide closer to centre?":d.lateFlip?"Where were you looking as you reached the gate?":
                !d.movedThroughGate?"Where did the first drift finish?":"How did the second catch feel compared with the first?";
            if(!d.earlyFlip&&!d.lateFlip&&d.movedThroughGate&&!(d.pending&Eight))
                b.next="Look at the next cone and feed gas back in as you catch.";
        }else if(power && d.gasTime>.45 && d.highGasTime>.9*d.gasTime && (d.wider>.25||d.ringAngleVariation>.7)){
            b.balance="You stayed deep in the gas after the break.";
            b.question="How much throttle did you need to keep it sliding?";
            b.next="Ease back to a holding throttle after the catch.";
        }else if(b.question.empty()){
            if(d.pushTime>.3)b.question="Could you feel the front tyres start to scrub?";
            else if(d.elapsedSlide>.4 && d.outside>.19*d.elapsedSlide)b.question=d.wider>d.tighter?"When did the cone start moving away from you?":"When did the circle start tightening up?";
            else if(d.gasSteps>.15 && d.ringAngleVariation>.55)b.question="Did the angle change with each press of the gas?";
            else if(d.pending&Lap)b.question="How did the car settle as you finished the circle?";
            else b.question="Where did you feel the rear tyres start to grip?";
        }
        if((d.pending&Gear) && !d.lostExit){b.question="Which gear is painted on this ring?";b.next="Choose the marked gear before you turn in.";}
    }else if(corner){
        b.question=s.offLineTime>.25?"Where did you run out of room on the line?":s.cornerLostDrift?"Did you feel the rear grip before the exit?":!s.initiated?"Where were you planning to break traction?":s.firstSlideAt>18?"How far into the bend were you before the slide began?":"Where did you start unwinding the steering?";
    }else{
        b.question=s.coneHit?"How much room did you leave for the rear?":s.lostLink?"Where did the momentum fade between waves?":
            s.earlyGaps>s.lateGaps?"Did you start switching before the midpoint?":"How much momentum did you carry into the next catch?";
    }
    if(!pad && !spin && !s.initiated && !s.coneHit && s.offLineTime<=.25)b.question="Did you feel the rear tyres break loose?";
    if(pad && !spin && d.elapsedSlide<.45)b.question="What did the rear do just after the break?";
    return b;
}
}
