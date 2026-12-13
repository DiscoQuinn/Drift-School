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
    double _pos_X=0,_pos_Y=0,_speed_x=12,_speed_y=0,_yaw=0,_yaw_rate=0;
    double _ebrakeCmd=0,_brakeCmd=0,_clutchCmd=0,_accelCmd=0,_steerCmd=0;
    int _gear=2;
    struct { double x=4.3,y=1.8; } _dimension;
    struct { double schoolClutchInput=0; struct { struct { double az=0; } relPos; } wheel[4]; } priv;
    double _wheelSpinVel(int) const {return 40;}
    double _wheelRadius(int) const {return .3;}
    double _wheelFz(int) const {return 3000;}
    double _wheelSlipOpt(int) const {return .15;}
    double _wheelSlipNorm(int) const {return 0;}
    double _wheelSlipSide(int) const {return 0;}
};
#include <school_station_coach.h>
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
int main() try {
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
            step(790+r*std::sin(theta),88+side*r*std::cos(theta),4);
        }
        check(run.initiated && run.firstSlideAt<-.9,"lost early initiation");
        for(double x=789;x>start;x-=1) step(x,88-side*r,0);
        check(!run.complete,"premature exit");
        step(start-.1,88-side*r,0);
        check(run.complete && run.cleanExit && grade(run)==10,"corner finish");
        std::array<std::string,12> report;
        run.offLineTime=.3;
        check(run.finish(report) && report[8]=="0/10 - Off course","corner off course");
        run.spin=true;
        check(run.finish(report) && report[8]=="0/10 - Spin","corner spin");
    }
    std::cout<<"V33 Manji and Full Corner checks passed\n";
    return 0;
} catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
