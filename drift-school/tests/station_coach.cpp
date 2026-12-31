// Exercise production sampling and grading with synthetic car snapshots.
#include <string>
#include <stdexcept>
#include <iostream>
#define SCHOOL_STATION_TEST
namespace schoolScores {
std::string verdict(int n, const std::string&) { return std::to_string(n); }
}
enum { FRNT_RGT, FRNT_LFT, REAR_RGT, REAR_LFT };
struct tCarElt {
    double _enginerpm=300,_enginerpmRedLine=700,_enginerpmMax=750;
    double _pos_X=0,_pos_Y=0,_speed_x=12,_speed_y=0,_yaw=0,_yaw_rate=0;
    double _ebrakeCmd=0,_brakeCmd=0,_clutchCmd=0,_accelCmd=0,_steerCmd=0;
    int _gear=2;
    struct { double x=4.3,y=1.8; } _dimension;
    struct { double schoolClutchInput=0,schoolSteerInput=0,schoolThrottleMapped=0,schoolBrakeInput=0;
    unsigned schoolClutchPresses=0,schoolHandbrakePresses=0; struct { struct { double az=0; } relPos; } wheel[4]; } priv;
    double _wheelSpinVel(int) const {return 40;}
    double _wheelRadius(int) const {return .3;}
    double _wheelFz(int) const {return 3000;}
    double _wheelSlipOpt(int) const {return .15;}
    double _wheelSlipNorm(int) const {return 0;}
    double _wheelSlipSide(int) const {return 0;}
};
namespace schoolDonut {
struct Session {void result(std::string,std::string){}} session;
}
#include <school_donut_lesson.h>
#include <school_eye.h>
#include <school_eye_projection.h>
using schoolStation::Lesson;
void check(bool ok,const char* message) { if(!ok) throw std::runtime_error(message); }
int grade(Lesson run) {
    std::array<std::string,12> out;
    check(run.finish(out),"missing grade");
    return std::stoi(out[8]);
}
Lesson waves(bool reverse, int error) {
    Lesson run; tCarElt car;
    for(int step=670;step<=std::ceil(schoolTraining::exitGate)+1;++step) {
        // Sample cone nine exactly before the driver unwinds to grip.
        const double x=step==std::ceil(schoolTraining::lastCone)?schoolTraining::lastCone:step;
        double wave=std::cos((x-695)*3.141592653589793/schoolTraining::spacing);
        car._pos_X=reverse ? schoolTraining::mirrorX-x : x;
        car._pos_Y=310+5*wave;
        car._speed_y=x>=690 && x<=schoolTraining::lastCone ? (wave>0?4:-4) : 0;
        // A smooth transfer crosses neutral in time but reaches full
        // detection angle later. Also test genuinely late and grip-only paths.
        if(error>=6 && x>=690 && x<=schoolTraining::lastCone){
            const double delay=error==7?7.0:3.5;
            car._speed_y=error==8?0:5*std::cos((x-695-delay)*3.141592653589793/schoolTraining::spacing);
        }
        if(x>=740 && x<=753) {
            if(error==1) car._speed_y=0;
            if(error==2) car._pos_Y=321;
            if(error==3) car._speed_y=40;
            if(error==4) {car._speed_y=70;car._yaw_rate=1;}
        }
        if(error==5 && x==746) car._pos_Y=310;
        run.sample((x-670)*.08,car);
    }
    return run;
}
void circles(int gear,int sign,int dip,bool rolling) {
    schoolDonut::Lesson a; tCarElt car; car._gear=gear;
    double r=schoolDonut::Lesson::figureRadius(gear);
    double t=0;
    if(gear==1) {
        car._pos_X=675; car._pos_Y=181; car._speed_y=4;
        for(int i=0;i<5;++i) {a.sample(t,car); t+=.02;}
        car._speed_y=0;
        for(int i=0;i<45;++i){a.sample(t,car); t+=.02;}
    }
    for(int i=0;i<760;++i) {
        double theta=sign*i*schoolDonut::pi/180;
        car._pos_X=675+r*std::cos(theta); car._pos_Y=200+r*std::sin(theta);
        car._speed_y=(i>=90 && i<90+dip)?1.55:4;
        car._yaw=theta+sign*schoolDonut::pi/2-std::atan2(car._speed_y,car._speed_x);
        car._steerCmd=i%2?1:-1;
        a.sample(t,car); t+=.02;
    }
    check(!a.figure,"donut assigned to figure eight");
    check(a.ring==gear && a.lapDirection==sign,"ring or direction");
    check(a.steerSteps==0,"assist attributed to student");
    if(dip>12) check(a.laps==1 && a.recovered==0,"long dropout");
    else check(a.laps==2 && a.recovered==(dip?1:0),"lap recovery");
    car._speed_y=0;
    if(!rolling) car._speed_x=0;
    for(int i=0;i<22;++i){a.sample(t,car); t+=.02;}
    a.finish();
    check(a.report[8]=="10","exit parity");
}
void eights(int gear) {
    schoolDonut::Lesson a;tCarElt car;car._gear=gear;
    const double r=schoolDonut::Lesson::figureRadius(gear);
    double t=0;
    for(int side:{-1,1}) for(int i=0;i<=360;++i) {
        double theta=(side<0?0:schoolDonut::pi)-side*i*schoolDonut::pi/180;
        car._pos_X=835+side*r+r*std::cos(theta);car._pos_Y=200+r*std::sin(theta);
        car._speed_y=side*4;
        car._yaw=theta-side*schoolDonut::pi/2-std::atan2(car._speed_y,car._speed_x);
        a.sample(t,car);t+=.02;
    }
    a.finish();
    std::cout<<"Figure "<<gear<<" identified "<<a.figureGear<<" flip "<<a.movedThroughGate<<" pending "<<a.pending<<" result "<<a.report[8]<<" "<<a.report[4]<<std::endl;
    check(a.figureGear==gear && a.movedThroughGate && (a.pending&schoolDonut::Eight),"figure link");
    check(a.report[3].find("Right loop")!=std::string::npos && a.report[8]=="10","figure report");
}
static void checkVision() {
    using namespace schoolEye;
    struct Marker {double x,y,z,u,v;bool visible;} marker{10,0,0,0,0,false};
    project(marker,{0,0,0},{1,0,0},{0,0,1},60,1.6);
    check(marker.visible && std::abs(marker.u-.5)<.001 && std::abs(marker.v-.5)<.001,"camera centre");
    marker.x=-1;
    project(marker,{0,0,0},{1,0,0},{0,0,1},60,1.6);
    check(!marker.visible,"reject behind-camera marker");
    auto arc=recognize(687.5,200,0,10,1);
    check(arc.valid && !arc.side && arc.turn==1,"recognize donut");
    check(!recognize(687.5,200,10,0,1).valid,"radial entry is not settled");
    double x,y;
    auto left=recognize(834,196,2,10,1);
    left.ahead(11,x,y);
    check(left.side==-1 && x>835 && y>200,"look past crossover");
    for(int n=0;n<3;n++){
        Result result;
        result.resolve(n,false,n,false,"AMPLE","ANGLE");
        check(!result.correct && result.next==n && result.detail.find("ANGLE")!=std::string::npos,"wrong answer retries");
        result.resolve(n,true,n,false,"ANGLE","ANGLE");
        check(result.next==n && result.progressText.find("saved")!=std::string::npos,"failed save retries");
        result.resolve(n,true,n,true,"ANGLE","ANGLE");
        check(result.correct && result.next==n+1,"correct advances");
        check(result.progressText.find(n==0?"2 more":n==1?"1 more":"badge earned")!=std::string::npos,"badge progress");
        result.resolve(n,true,3,true,"ANGLE","ANGLE");
        check(result.progressText.find("already")!=std::string::npos,"earned badge survives replay");

        Drill finish;finish.begin(n,0);
        finish.index=4;finish.showing=finish.locked=true;finish.route=arc;
        check(finish.finalLetter(),"gold final letter");
        finish.remaining=finish.nearLimit();finish.visible=.5;finish.last=10;
        finish.finishLetter(10);
        check(!finish.showing && !finish.quiz && finish.quizAt<0,"fade before passage");
        finish.sample(10.25,arc,10,.3,.6,false);
        check(finish.quizAt<0,"wait for actual passage");
        finish.sample(10.9,arc,10,.3,.6,false);
        check(!finish.quiz && finish.quizAt==11.9,"one second from pass");
        finish.sample(11.89,arc,10,.3,.6,false);
        check(!finish.quiz,"do not quiz early");
        finish.sample(11.91,arc,10,.3,.6,false);
        check(finish.quiz && !finish.showing,"quiz after final delay");
        finish.restart(12,"reset");
        check(!finish.quiz && finish.quizAt<0 && !finish.finalLetter(),"clear delayed quiz");
    }
    const double farMetres[]={11,16.8,23.8};
    for(int level=0;level<3;++level) for(int gear=1;gear<=3;++gear)
    for(int sign:{-1,1}) for(bool eight:{false,true}) {
        Drill d; d.begin(level,13);
        check(d.nearLimit()==4+level*2 && std::abs(d.farLimit()-farMetres[level])<.001,"distance steps");
        std::string seen;
        const double radius=12.5*(1<<(gear-1)), omega=gear==1?.8:.5;
        const double expected=pi*(1<<level);
        double previous=-1;
        for(int i=0;i<8000 && !d.quiz;++i) {
            const double travelled=.02*i*omega;
            const bool right=eight && int(travelled/(2*pi))%2;
            const int turn=right?-sign:sign;
            double a=(right?pi:0)+turn*travelled;
            double cx=eight?(right?835+radius:835-radius):675;
            double speed=omega*radius;
            auto current=recognize(cx+radius*std::cos(a),200+radius*std::sin(a),
                -speed*turn*std::sin(a),speed*turn*std::cos(a),gear);
            bool before=d.showing;
            d.sample(.02*i,current,speed,.36*turn,omega*turn,before);
            if(!before && d.showing) {
                if(previous>=0)check(std::abs(travelled-previous-expected)<.021,"letter spacing");
                previous=travelled;
                seen+=d.letter();
            }
        }
        check(d.quiz && seen==d.choice(d.answer),"recognition quiz");
        if(!level) check(seen=="ANGLE","first word");
    }
    Drill d; d.begin(0,0);
    for(int i=0;i<200;++i)d.sample(i*.02,arc,10,.3,.6,false);
    check(d.locked && d.index==0,"do not count invisible letters");
    d.sample(4,arc,10,1.5,1,true);
    check(!d.locked && d.message=="Reset - spin","spin reset");
    for(int i=0;i<100;++i)d.sample(5+i*.02,left,10,.3,.6,true);
    d.sample(7.3,Arc{},10,0,0,false);
    auto right=recognize(836,204,2,10,1);
    d.sample(7.4,right,10,-.3,-.6,false);
    check(d.locked,"preserve an ordinary crossover");
    for(int i=1;i<=55;++i)d.sample(7.4+.02*i,right,10,0,0,false);
    check(!d.locked && d.index==0,"reset after a long grip interval");
}

int main() try {
    checkVision();
    {
        using namespace schoolDonut;
        schoolDonut::Lesson a;
        a.figure=a.running=true;
        a.startGear=1;
        for(int i=0;i<30;++i){a.time+=.02;a.identifyFigureRing(785,200,.02);}
        check(a.figureGear==2,"outer approach");
        for(int i=0;i<30;++i){a.time+=.02;a.identifyFigureRing(810,200,.02);}
        check(a.figureGear==1,"correct provisional ring");
        schoolDonut::Lesson unknown;
        unknown.figure=unknown.running=true;
        unknown.elapsedSlide=3;
        unknown.finish();
        check(unknown.report[8].find("Unscored")==0,"uncertain exercise");
        schoolCoaching::SlideResponse stable,rocking;
        for(int i=0;i<60;i++){
            stable.observe(.11*i,.4,1.2,.02*i);
            rocking.observe(.11*i,.4,i%2?.6:1.3,0);
        }
        check(!stable.beats && rocking.beats>=2,"body response");
        ReviewMemory history;
        schoolStation::Lesson none;
        schoolDonut::Lesson d;
        d.elapsedSlide=5;d.startGear=1;d.lostAngle=d.heldPower=true;
        d.report[8]="7/10";
        for(int i=0;i<7;i++){
            auto b=assess(d,none);
            focus(b,d,none,history);
            check(b.phase==2 && b.next.find("countersteer")!=std::string::npos,"power already held");
        }
        check(history.recent.begin()->second.size()==5,"review history cap");
        d.report[8]="10/10";
        auto praise=assess(d,none);
        focus(praise,d,none,history);
        check(praise.phase<0 && praise.question.empty(),"perfect praise only");
    }
    using schoolDonut::coachTap;using schoolDonut::Tap;
    check(coachTap(false,false)==Tap::Start && coachTap(true,false)==Tap::Review &&
          coachTap(false,true)==Tap::Clear,"start review clear");
    {
        schoolDonut::Lesson d;
        schoolStation::Lesson s;
        d.inputs.clutches=4;d.report[8]="10/10 - GOLD - Badge earned";d.elapsedSlide=5;
        for(int i=0;i<4;++i){
            d.figure=i==1;
            s.kind=i<2?schoolStation::Lesson::Kind::None:i==2?schoolStation::Lesson::Kind::Corner:schoolStation::Lesson::Kind::Manji;
            auto b=assess(d,s);
            check(b.perfect && b.question.empty() && b.balance.find("restarting")==std::string::npos,"affirm perfect runs");
            d.report[8]="7/10 - Needs improvement";
            b=assess(d,s);
            check(!b.perfect && b.question.find('?')!=std::string::npos && !b.next.empty(),"question plus action");
            d.report[8]="10/10 - SILVER";
        }
        d.report[8]="0/10 - Spin";s.kind=schoolStation::Lesson::Kind::None;
        d.standing=true;d.entry="Clutch kick";d.spunAtBreak=true;d.spun=true;d.peakRear=12;d.earlySlip=.9;
        auto b=assess(d,s);check(b.setup.find("rest")!=std::string::npos && b.next.find("softer")!=std::string::npos,"big kick from rest");
    }
    for(int hz:{30,60,120,240}) for(int side:{-1,1}) for(bool caught:{false,true}) {
        schoolReview::Inputs history;
        tCarElt car;
        for(int frame=0;frame<=hz;frame++){
            double t=double(frame)/hz;
            car.priv.schoolSteerInput=(caught || t>.54)?side:0;
            car.priv.schoolThrottleMapped=caught && t<.32?1:0;
            history.sample(t,1./hz,car,side*(.23+1.14*t),10,true);
        }
        history.spinWindow(1.);
        check(history.atLock==caught && history.powerAtLock==caught && history.delayed!=caught,"countersteer history");
    }
    {
        schoolDonut::Lesson d;
        Lesson s;
        d.spun=true;d.lateCatchOnSpin=true;d.entry="Clutch kick from mid revs.";
        auto b=assess(d,s);
        check(b.start.find("Accel")!=std::string::npos && b.balance.find("countersteer")!=std::string::npos,"late catch");
        d.lateCatchOnSpin=false;d.droveTooHard=true;
        check(assess(d,s).next!=b.next,"spin feedback must depend on evidence");
        d.spun=false;d.figure=true;d.figureGear=1;d.elapsedSlide=4;d.earlyFlip=true;
        check(assess(d,s).setup.find("donut")==std::string::npos,"wrong exercise in setup");
        check(assess(d,s).exit.find("before")!=std::string::npos,"early link");
        s.kind=Lesson::Kind::Corner;s.initiated=true;s.cornerLostDrift=true;
        check(assess(d,s).balance.find("gripped")!=std::string::npos,"corner coaching");
        s.kind=Lesson::Kind::Manji;s.lostLink=true;
        check(assess(d,s).exit.find("straightened")!=std::string::npos,"wave coaching");
    }
    for(int g=1;g<=3;++g) {
        std::cout<<"Donut gear "<<g<<std::endl;
        for(int sign:{-1,1}) for(int dip:{0,6,18}) for(bool rolling:{false,true}) circles(g,sign,dip,rolling);
        eights(g);
    }
    for(bool reverse:{false,true}) {
        check(grade(waves(reverse,6))==10,"smooth reversal before full slide angle");
        check(grade(waves(reverse,7))<8,"late reversal");
        check(grade(waves(reverse,8))==0,"grip slalom");
        auto run=waves(reverse,0);
        check(run.kind==Lesson::Kind::Manji && run.manjiDirection==(reverse?-1:1),"Manji entry direction");
        check(run.complete,reverse?"reverse finish gate":"forward finish gate");
        check(!run.slidePastFinish,"still sliding beyond cone nine");
        check(std::count(run.transitions.begin(),run.transitions.end(),true)==8,"switches");
        check(grade(run)==10,"perfect waves");
        const char* reasons[]={"","Drift link broken","Off course","Over-rotation","Spin","Cone contact"};
        for(int err=1;err<=5;++err) {
            auto bad=waves(reverse,err);
            std::array<std::string,12> report;
            check(bad.finish(report) && report[8]==std::string("0/10 - ")+reasons[err],"failure reason");
        }
        run.transitions[0]=run.transitions[1]=run.transitions[2]=false;
        check(grade(run)>=8,"five switches");
        run.transitions[3]=false;
        check(grade(run)<8,"four switches");
        run.amplitudes[1]=8;
        schoolDonut::Lesson pad;
        run.finish(pad.report);
        schoolDonut::ReviewMemory memory;
        auto b=schoolDonut::assess(pad,run);
        schoolDonut::focus(b,pad,run,memory);
        check(b.phase==2 && b.reason=="Transition timing","timing is the failing condition");
    }
    const double lengths[]={18.5,37,69.375};
    for(int gear=1;gear<=3;++gear) for(int side:{-1,1}) {
        Lesson run; tCarElt car; car._gear=gear;
        double t=0, r=schoolTraining::cornerRadius[gear-1], start=790-lengths[gear-1];
        auto step=[&](double x,double y,double vy){
            car._pos_X=x;car._pos_Y=y;car._speed_y=vy;
            run.sample(t,car); t+=.05;
        };
        step(start-1,88+side*r,0);
        for(double x=start;x<790;x+=1) step(x,88+side*r,4);
        for(int a=0;a<=180;++a) {
            double theta=a*3.141592653589793/180;
            double margin=schoolTraining::cornerHalfWidth[gear-1]-1.25;
            step(790+(r-margin)*std::sin(theta),88+side*(r+margin)*std::cos(theta),4);
        }
        check(run.initiated && run.firstSlideAt<-.9,"lost early initiation");
        for(double x=789;x>start;x-=1) step(x,88-side*r,0);
        check(!run.complete,"premature exit");
        step(start-.1,88-side*r,0);
        check(run.complete && run.cleanExit && grade(run)==10,"corner finish");
        std::array<std::string,12> report;
        run.apexError=3.2;check(grade(run)==9,"missed apex");
        run.offLineTime=.3;
        check(run.finish(report) && report[8]=="0/10 - Off course","corner off course");
        run.spin=true;
        check(run.finish(report) && report[8]=="0/10 - Spin","corner spin");
    }
    std::cout<<"Donut, figure eight, Manji and Full Corner checks passed\n";
    return 0;
} catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
