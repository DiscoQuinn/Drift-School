#pragma once
#include <cmath>
#include "school_campus.h"
#include "school_hud_steering.h"
#include <locale>
#include <algorithm>
#include <vector>
#include <sstream>
#include <string>

// Playback is sampled by time. No force, input, score or collision code runs here.
namespace schoolDemo {
// Legacy Windows portability headers rewrite hypot even when qualified.
static double distance2D(double x,double y){return std::sqrt(x*x+y*y);}
static const double pi=3.141592653589793;
enum Station { Intro, Donut, Eight, Manji, Corner, Stations };
// Parking is a live HUD. Only arm the shared handbrake/select button
// after navigation. Tab visits every action, including an odd final row.
struct Parking {
    enum Action { Demo, Ghost, Guide, CoachHelp, Book, Eye, Count };
    int site=-1, selected=-1, detail=-1, mouseDown=-1;
    unsigned held=~0u;
    int count() const {return site<0?0:site==Donut||site==Eight?6:5;}
    int rowCount() const {return (count()+1)/2;}
    static int left(int n){return 18+187*(n%2);}
    static int bottom(int n){return 288-31*(n/2);}
    int hit(int x,int y) const {
        for(int n=0;n<count();++n)
            if(x>=left(n)&&x<left(n)+181&&y>=bottom(n)&&y<bottom(n)+27)return n;
        return -1;
    }
    // Bit order is up, down, left, right, A, Tab and primary click.
    int poll(int bayId,unsigned keys,int hover){
        if(site!=bayId){*this=Parking{};site=bayId;}
        unsigned press=keys&~held, release=held&~keys;
        held=keys;
        if(site<0)return -1;
        if(press&64)mouseDown=hover;
        if(release&64){
            int start=mouseDown;mouseDown=-1;
            if(start>=0 && start==hover && start<count())return start;
        }
        if(press&32)selected=(selected+1)%count();
        else if(press&15){
            if(selected<0)selected=(press&8)?1:0;
            else if(press&12){
                if((selected^1)<count())selected^=1;
            }else{
                int row=(selected/2+rowCount()+((press&1)?-1:1))%rowCount();
                selected=row*2+(selected%2);
                if(selected>=count())--selected;
            }
        }else if(press&16)return selected;
        return -1;
    }
};
// Instructor menu is a two-column grid. Hidden buttons never accept A.
struct Navigation {
    bool shown[8]={};
    int selected=0;
    void begin(bool recorded,bool phaseAvailable,bool latest,bool atPart){
        shown[0]=shown[1]=recorded;
        shown[2]=shown[3]=shown[5]=shown[7]=true;
        shown[4]=phaseAvailable;shown[6]=latest;
        selected=phaseAvailable?4:atPart?3:recorded?0:latest?6:2;
    }
    void move(int rows){
        if(!rows){
            if(shown[selected^1])selected^=1;
            return;
        }
        for(int step=1;step<=4;step++){
            int next=(selected+8+step*rows*2)%8;
            if(shown[next]){selected=next;return;}
        }
    }
};
struct Site { const char* name; const char* file; double x,y; const char* guide; };
static const Site sites[]={
    {"Four parts of a drift","intro",880.5,99.25,"Park on a colour for a hint. Follow the dashes through the bend."},
    {"Donuts","donut",814,133,"Start on the inner ring in first. Hold the same arc around the cone."},
    {"Figure 8s","figure-eight",747,187,"Link the two inner circles. Catch the new slide through the middle."},
    {"Manji","manji",764,274,"Use second gear. Follow the wave and leave the blue cones clear."},
    {"Full Corner","corner-left",801,200,"Follow the inside U in first. Look ahead along the yellow line."}
};
static int bay(double x,double y){
    for(int i=0;i<Stations;++i)
    {
        double dx=x-sites[i].x,dy=y-sites[i].y;
        if(std::abs(dx)<=(i==Intro?2.85:2.6) && std::abs(dy)<=(i==Intro?5.1:4.1))return i;
    }
    return -1;
}
static int closest(double x,double y){
    double best=1e9;int area=0;
    for(int i=0;i<Stations;i++){
        auto p=schoolCampus::local(i,x,y);
        double d=i==Manji?std::abs(y-305)*2:
            i==Corner?distance2D(x-883,y-184):i==Intro?distance2D(x-879,y-79):
            i==Eight?distance2D(std::abs(p.x-835)-45,p.y-200):distance2D(x-790,y-78);
        if(d<best){area=i;best=d;}
    }
    return area;
}
static int phase(double x,double y){
    auto p=schoolCampus::local(Intro,x,y);x=p.x;y=p.y;
    if(x>=669 && x<=696 && std::abs(y-289)<=4)return x<690?0:1;
    if(x>=696 && y>=271 && std::abs(distance2D(x-696,y-271)-18)<=4)
        return std::atan2(x-696,y-271)*18<5?1:2;
    if(std::abs(x-714)<=4 && y>=257 && y<271)return 3;
    return -1;
}
struct Wheel { double x,y,z,camber,rotation,angle,spin,load; };
struct Frame {
    double t,x,y,yaw,gas,brake,steer,clutch,hand,rpm;
    double gear,z,roll,pitch,pose[4][3];
    Wheel wheel[4];
    double appliedSteer;
};
// Track practice on the paint without assigning a grade.
struct IntroPass {
    unsigned visited=0;
    double last=-1,held=0,best=0;
    bool wasSliding=false;
    void sample(double now,double x,double y,double vx,double vy){
        int part=phase(x,y);
        if(part>=0)visited|=1u<<part;
        double slip=std::abs(std::atan2(vy,vx));
        bool sliding=part>=0 && vx>0 && vx*vx+vy*vy>=4 && slip>=.16 && slip<=1.2;
        held=sliding && wasSliding && now>last && now-last<=.25?held+now-last:0;
        best=std::max(best,held);
        wasSliding=sliding;last=now;
    }
};
// Only the ride clock is scaled. Ghost and simulation use live time.
struct RideClock {
    unsigned last=0;
    double elapsed=0;
    int level=2;
    bool paused=false;
    double rate()const{return level==0?.25:level==1?.5:1.;}
    void restart(unsigned now){last=now;elapsed=0;paused=false;}
    void advance(unsigned now){
        if(!paused)elapsed+=(now-last)*.001*rate();
        last=now;
    }
    void change(unsigned now,int delta){
        advance(now);
        if(delta)level=std::max(0,std::min(2,level+delta));
        else paused=!paused;
    }
};
struct Clip {
    std::vector<Frame> frames;
    bool recorded=false;
    double displayLock=0;
    double length()const{return frames.empty()?0:frames.back().t;}
    // Use only explicitly supplied motion files. Never scan student logs.
    bool read(std::istream& input){
        std::vector<Frame> rows;
        Frame p;
        std::string line;
        while(std::getline(input,line)){
            if(line.empty())continue;
            std::istringstream row(line);
            if(!(row>>p.t>>p.x>>p.y>>p.yaw>>p.gas>>p.brake>>p.steer>>p.clutch>>p.hand>>p.rpm)
               || !(p.t>=0 && p.t<=180 && p.x>=600 && p.x<=980 && p.y>=10 && p.y<=390
               && std::abs(p.yaw)<100 && std::abs(p.steer)<=1.01 && p.gas>=0 && p.gas<=1.01
               && p.brake>=0 && p.brake<=1.01 && p.clutch>=0 && p.clutch<=1.01
               && p.hand>=0 && p.hand<=1 && p.rpm>=0 && p.rpm<16000)
               || (rows.empty()?p.t!=0:p.t<=rows.back().t) || rows.size()>20000)return false;
            p.appliedSteer=p.steer;
            rows.push_back(p);
        }
        if(rows.size()<3 || rows.back().t<2)return false;
        displayLock=0;frames.swap(rows);recorded=true;return true;
    }
    // Only the explicitly selected file is opened. Preserve source timing.
    bool recording(std::istream& in){
        std::string line;
        if(!std::getline(in,line)||line.find("school-skidpad; layout=fork-1;")==std::string::npos ||
           !std::getline(in,line)||line.find("sim_s,x_m,y_m,body_heading_rad,")!=0 ||
           line.find(",fr_steer_rad,")==std::string::npos || line.find(",rl_load_N")==std::string::npos)return false;
        std::vector<Frame> rows;
        while(std::getline(in,line)){
            if(line.empty()||line[0]=='#')continue;
            std::replace(line.begin(),line.end(),',',' ');
            std::istringstream src(line);src.imbue(std::locale::classic());
            double v[71];
            for(double& x:v)if(!(src>>x)||!std::isfinite(x)||std::abs(x)>1e8)return false;
            if(!(src>>std::ws).eof()||v[0]<0||v[0]>600||v[1]<580||v[1]>1010||v[2]<0||v[2]>400||
               v[12]<0||v[12]>1700||rows.size()>65000)return false;
            Frame f={v[0],v[1],v[2],v[3],v[13],v[14],v[15],v[16],v[19],v[12]*30/pi,v[9],v[24],v[25],v[26]};
            f.appliedSteer=v[8];
            int k=27;
            for(auto& r:f.pose)for(double& x:r)x=v[k++];
            for(auto& w:f.wheel){
                w={v[k],v[k+1],v[k+2],v[k+3],v[k+4],v[k+5],v[k+6],v[k+7]};k+=8;
            }
            if(rows.empty()?f.t!=0:f.t<rows.back().t)return false;
            if(!rows.empty() && f.t==rows.back().t)rows.back()=f;
            else rows.push_back(f);
        }
        if(rows.size()<3||rows.back().t<2)return false;
        schoolHud::LockVotes lock;
        for(const auto& f:rows)lock.sample(f.appliedSteer,f.wheel[0].angle,f.wheel[1].angle);
        displayLock=lock.limit();
        frames.swap(rows);recorded=true;return true;
    }
    Frame at(double time)const{
        if(frames.empty())return Frame{};
        auto b=std::lower_bound(frames.begin(),frames.end(),time,
            [](const Frame& f,double t){return f.t<t;});
        if(b==frames.begin())return *b;
        if(b==frames.end())return frames.back();
        const Frame& a=*(b-1);
        double u=(time-a.t)/(b->t-a.t);
        auto blend=[u](double x,double y){return x+(y-x)*u;};
        double d=b->yaw-a.yaw;
        Frame out={time,blend(a.x,b->x),blend(a.y,b->y),a.yaw+u*std::atan2(std::sin(d),std::cos(d)),
            blend(a.gas,b->gas),blend(a.brake,b->brake),blend(a.steer,b->steer),
            blend(a.clutch,b->clutch),u<.5?a.hand:b->hand,blend(a.rpm,b->rpm)};
        out.appliedSteer=blend(a.appliedSteer,b->appliedSteer);
        out.gear=u<.5?a.gear:b->gear;
        out.z=blend(a.z,b->z);out.roll=blend(a.roll,b->roll);out.pitch=blend(a.pitch,b->pitch);
        for(int i=0;i<4;i++){
            for(int j=0;j<3;j++)out.pose[i][j]=blend(a.pose[i][j],b->pose[i][j]);
            const Wheel& l=a.wheel[i];const Wheel& r=b->wheel[i];
            double delta=r.rotation-l.rotation;
            double expected=(b->t-a.t)*(l.spin+r.spin)*.5;
            delta+=2*pi*std::round((expected-delta)/(2*pi));
            out.wheel[i]={blend(l.x,r.x),blend(l.y,r.y),blend(l.z,r.z),blend(l.camber,r.camber),
                l.rotation+u*delta,blend(l.angle,r.angle),blend(l.spin,r.spin),blend(l.load,r.load)};
        }
        return out;
    }
    // Never play the full clip under a phase-specific label.
    bool segment(int part,double& start,double& finish)const{
        if(!recorded || part<0 || part>3)return false;
        double a=-1,b=-1;
        for(const auto& f:frames){
            if(phase(f.x,f.y)!=part)continue;
            if(a<0)a=f.t;
            if(b>=0 && f.t-b>.25)break;
            b=f.t;
        }
        if(b<=a)return false;
        start=std::max(0.,a-.8);finish=std::min(length(),b+.6);
        return true;
    }
    // Path illustrations, never presented as recorded controls.
    void guide(int site){
        frames.clear();recorded=false;
        const double lengths[]={77,25*pi,50*pi,262,57+12.6*pi};
        double length=lengths[site],speed=site==Manji?15:10;
        int count=int(std::ceil(60*length/speed));
        for(int i=0;i<=count;++i){
            double s=length*i/count,x=0,y=0,h=0;
            if(site==Intro){
                double t=std::min(pi/2,std::max(0.,(s-35)/18));
                x=std::min(696.,661+s)+18*std::sin(t);
                y=271+18*std::cos(t)-std::max(0.,s-35-9*pi);
                h=-t-.49*std::min(1.,std::max(0.,std::min((s-29)/7,(69-s)/9)));
            }else if(site==Donut){
                double t=s/12.5;
                x=675+12.5*std::sin(t);y=200-12.5*std::cos(t);h=t+.43;
            }else if(site==Eight){
                double side=s<25*pi?-1.:1., t=s/12.5;
                x=835+side*12.5*(1-std::cos(t));y=200+12.5*std::sin(t);
                h=pi/2-side*t-side*.44*std::tanh(4*std::sin(t*.5)*(-side));
            }else if(site==Manji){
                x=655+s;
                double t=(x-695)*pi/25.3,amp=std::min(1.,std::max(0.,std::min((x-675)/12,(917-x)/12)));
                y=310+5*std::cos(t)*amp;
                h=std::atan(-5*pi/25.3*std::sin(t)*amp)-.45*std::cos(t)*amp;
            }else{
                double t=std::min(pi,std::max(0.,(s-28.5)/12.6));
                x=std::min(790.,761.5+s)+12.6*std::sin(t)-std::max(0.,s-28.5-12.6*pi);
                y=88-12.6*std::cos(t);
                h=t+.46*std::min(1.,std::max(0.,std::min((s-23)/7,(75-s)/9)));
            }
            auto pose=schoolCampus::world(site,x,y,h);
            frames.push_back({s/speed,pose.x,pose.y,pose.h,0,0,0,0,0,0});
        }
    }
};
}
