#pragma once
#include <cmath>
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
struct Site { const char* name; const char* file; double x,y; const char* guide; };
static const Site sites[]={
    {"Four parts of a drift","intro",693.5,262,"Park on a colour for a hint. Follow the dashes through the bend."},
    {"Donuts","donut",664.5,130,"Start on the inner ring in first. Hold the same arc around the cone."},
    {"Figure 8s","figure-eight",864.5,250,"Link the two inner circles. Catch the new slide through the middle."},
    {"Manji","manji",683.5,329,"Use second gear. Follow the wave and leave the blue cones clear."},
    {"Full Corner","corner-left",794.5,154,"Follow the inside U in first. Look ahead along the yellow line."}
};
static int bay(double x,double y){
    for(int i=0;i<Stations;++i)
        if(std::abs(x-sites[i].x)<=2.6 && std::abs(y-sites[i].y)<=4.1)return i;
    return -1;
}
static int phase(double x,double y){
    if(x>=669 && x<=696 && std::abs(y-289)<=4)return x<690?0:1;
    if(x>=696 && y>=271 && std::abs(distance2D(x-696,y-271)-18)<=4)
        return std::atan2(x-696,y-271)*18<5?1:2;
    if(std::abs(x-714)<=4 && y>=257 && y<271)return 3;
    return -1;
}
struct Frame { double t,x,y,yaw,gas,brake,steer,clutch,hand,rpm; };
struct Clip {
    std::vector<Frame> frames;
    bool recorded=false;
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
            rows.push_back(p);
        }
        if(rows.size()<3 || rows.back().t<2)return false;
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
        return {time,blend(a.x,b->x),blend(a.y,b->y),a.yaw+u*std::atan2(std::sin(d),std::cos(d)),
            blend(a.gas,b->gas),blend(a.brake,b->brake),blend(a.steer,b->steer),
            blend(a.clutch,b->clutch),u<.5?a.hand:b->hand,blend(a.rpm,b->rpm)};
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
            frames.push_back({s/speed,x,y,h,0,0,0,0,0,0});
        }
    }
};
}
