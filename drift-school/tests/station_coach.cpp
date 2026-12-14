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
struct Run {void reset(double){} void sample(double,const tCarElt&){}};
void retain(std::string,int,bool,const Run&){}
struct Session {void result(std::string,std::string){}} session;
}
#include <school_donut_lesson.h>
using schoolStation::Lesson;
void check(bool ok,const char* message) { if(!ok) throw std::runtime_error(message); }
int grade(Lesson run) {
    std::array<std::string,12> out;
    check(run.finish(out),"missing grade");
    return std::stoi(out[8]);
}
Lesson waves(bool reverse, int error) {
    Lesson run; tCarElt car;
    for(int x=670;x<=892;++x) {
        double wave=std::cos((x-695)*3.141592653589793/22);
        car._pos_X=reverse ? 1566-x : x;
        car._pos_Y=310+5*wave;
        car._speed_y=x>=690 && x<=871 ? (wave>0?4:-4) : 0;
        if(x>=740 && x<=753) {
            if(error==1) car._speed_y=0;
            if(error==2) car._pos_Y=321;
            if(error==3) car._speed_y=40;
            if(error==4) {car._speed_y=70;car._yaw_rate=1;}
        }
        if(error==5 && x==739) car._pos_Y=310;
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
int main() try {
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
        auto run=waves(reverse,0);
        check(run.complete && !run.slidePastFinish,"finish");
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
    std::cout<<"V35 donut, figure eight, Manji and Full Corner checks passed\n";
    return 0;
} catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
