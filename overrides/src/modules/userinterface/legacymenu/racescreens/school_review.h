#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <string>
namespace schoolReview {
using Report=std::array<std::string,12>;
inline std::string num(double v) { return std::to_string(int(std::round(v))); }
inline std::string tenths(double v) {
    int a=int(std::round(10*std::abs(v)));
    return std::string(v<0?"-":"")+std::to_string(a/10)+"."+std::to_string(a%10);
}
// Summarize a half-second of driver intent independently of the assisted rack.
struct Inputs {
    struct Point { double t,slip,gas,steer,speed,side; };
    std::array<Point,512> history{};
    int next=0,count=0,clutches=0,pulls=0;
    double first=-1,lastGas=0,lastSteer=0,lastClutch=-10,lastHand=-10;
    double lastBrake=-10,lastLift=-10,lastPress=-10,held=0,braking=0;
    unsigned cp=0,hp=0;
    bool down=false;
    std::string event;
    template<class Car> void sample(double t,double dt,const Car& c,double slip,double speed,bool drift) {
        const auto& p=c.priv;
        double gas=p.schoolThrottleMapped, steer=p.schoolSteerInput;
        if(first<0) {first=t; cp=p.schoolClutchPresses; hp=p.schoolHandbrakePresses;}
        if(drift && t-first>.35) {
            if(p.schoolClutchPresses>cp) clutches+=int(p.schoolClutchPresses-cp);
            if(p.schoolHandbrakePresses>hp) pulls+=int(p.schoolHandbrakePresses-hp);
        }
        if(p.schoolHandbrakePresses!=hp || c._ebrakeCmd) lastHand=t;
        if(p.schoolClutchInput>.5) {down=true;lastPress=t;}
        else if(down){lastClutch=t;down=false;}
        if(p.schoolBrakeInput>.15) {lastBrake=t;braking+=dt;}
        if(c._ebrakeCmd) held+=dt;
        if(lastGas-gas>.18) lastLift=t;
        cp=p.schoolClutchPresses;hp=p.schoolHandbrakePresses;
        history[next]={t,std::abs(slip),gas,steer,speed,slip};
        next=(next+1)%512;count=std::min(count+1,512);
        lastGas=gas;lastSteer=steer;
    }
    // Compare the requested countersteer during the build-up with the final catch.
    // Weight by elapsed time, not frame count. Never infer steering from a spin alone.
    bool atLock=false,delayed=false,powerAtLock=false,spinSeen=false;
    void spinWindow(double t) {
        if(spinSeen || count<2)return;
        spinSeen=true;
        const Point end=history[(next+511)%512];
        double later=t,lock=0,open=0,powered=0,catchTime=0;
        for(int i=2;i<=count;i++){
            const Point& p=history[(next+512-i)%512];
            const double age=t-p.t,dt=later-p.t;
            if(age>1.05 || dt>.10 || p.side*end.side<=0 || p.speed<2)break;
            later=p.t;
            if(dt<=0 || p.slip<.22 || p.slip>end.slip-.06)continue;
            const double counter=p.side>0?p.steer:-p.steer;
            if(age>.42 && p.slip<.95) {
                if(counter>.88){lock+=dt;if(p.gas>.65)powered+=dt;}
                if(std::abs(counter)<.16)open+=dt;
            }
            if(age<=.42 && counter>.6)catchTime+=dt;
        }
        atLock=lock>.19;
        powerAtLock=powered>.11;
        delayed=!atLock && open>.18 && catchTime>.09;
    }
    void capture(double t) {
        if(!event.empty() || !count) return;
        auto end=history[(next+511)%512],begin=end;
        double avg=0;int n=0;
        for(int i=1;i<=count;++i) {
            auto p=history[(next+512-i)%512]; if(t-p.t>.51) break;
            begin=p;avg+=p.gas;++n;
        }
        if(n && t-begin.t>.05)
            event=tenths(t-first)+" s in: "+num(begin.slip*57.296)+" to "+num(end.slip*57.296)+
                " deg in "+tenths(t-begin.t)+" s, avg gas "+num(100*avg/n)+"%.";
    }
    std::string method(double t) const {
        if(t-lastHand<.45) return "handbrake";
        if(t-lastClutch<.45) return "clutch release";
        if(t-lastBrake<.4) return "foot brake";
        if(t-lastLift<.45) return "lift";
        return lastGas>.55 ? "power" : "steering / momentum";
    }
    std::string summary() const {
        return "Mid-run: "+num(clutches)+" clutch, "+num(pulls)+" handbrake pulls. Brake time "+tenths(braking)+" s.";
    }
};
struct History {
    int runs=0,total=0,best=0,last=0,repeats=0;
    std::string issue;
    double mean() const {return runs?double(total)/runs:0;}
};
inline History read(const std::string& key) {
    History h;
#ifndef SCHOOL_STATION_TEST
    std::ifstream in(std::string(GfLocalDir())+"telemetry/v35-"+key+".txt");
    if(!(in>>h.runs>>h.total>>h.best>>h.last>>h.repeats>>h.issue) || h.runs<0 || h.runs>10000000) return {};
#endif
    return h;
}
inline void review(Report& out,const std::string& key,int score,const std::string& issue,
                   const std::string& next,const std::string& detail,const std::string& transfer="") {
    auto h=read(key);
    int repeat=issue==h.issue ? h.repeats+1 : 1;
    out[9]=detail;
    out[10]="Next: "+next;
    out[11]=h.runs ? "Previous "+num(h.last)+"/10   Best "+num(h.best)+"/10   Avg "+tenths(h.mean())+
        " ("+num(h.runs)+" runs)" : "First recorded V35 attempt for this exercise.";
    if(repeat>=2 && issue!="clean") out[11]+="   Repeat: "+issue+" x"+num(repeat);
    else if(!transfer.empty()) out[11]+="   "+transfer;
#ifndef SCHOOL_STATION_TEST
    const std::string dir=std::string(GfLocalDir())+"telemetry/";
    GfDirCreate(dir.c_str());
    std::ofstream file(dir+"v35-"+key+".txt");
    file<<h.runs+1<<" "<<h.total+score<<" "<<std::max(h.best,score)<<" "<<score<<" "<<repeat<<" "<<issue<<std::endl;
    if(!file) out[11]="History could not be saved.";
#endif
}
inline std::string sideAdvice(int gear) {
    auto a=read("donut-"+num(gear)+"-cw"),b=read("donut-"+num(gear)+"-ccw");
    if(!a.runs || !b.runs || std::abs(a.mean()-b.mean())<1) return "";
    return a.mean()<b.mean() ? "Practise CW donuts." : "Practise CCW donuts.";
}
}
