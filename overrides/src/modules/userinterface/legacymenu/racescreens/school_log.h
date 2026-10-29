#pragma once
#include <cstdio>
#include <zlib.h>
#include <cmath>
#include <string>
#include <sstream>
#include <iomanip>
#include <locale>
#include <ctime>

// Portable file/sampling core. UI supplies coherent public race snapshots.
class SchoolLog {
    gzFile file=nullptr;
    double last=-1e30,first=0;
    unsigned rows=0;
public:
    std::string path,status="Ready";
    double referenceX=800,referenceY=200,targetRadius=50;
    bool active() const {return file!=nullptr;}
    ~SchoolLog(){stop();}
    void stop(){if(file){bool ok=gzclose(file)==Z_OK;file=nullptr;status=ok?"Saved "+std::to_string(rows)+" samples":"ERROR closing log";}}
    bool start(const std::string& name,const std::string& metadata,const std::string& columns){
        stop();path=name;file=gzopen(path.c_str(),"wb6");rows=0;last=-1e30;
        if(!file){status="ERROR: cannot create log";return false;}
        const std::string header=metadata+"\n"+columns+"\n";
        if(gzwrite(file,header.data(),static_cast<unsigned>(header.size()))!=static_cast<int>(header.size())){stop();status="ERROR writing header";return false;}
        status="RECORDING";return true;
    }
    bool due(double t) const {return active()&&std::isfinite(t)&&(last<-1e20||t-last>=.019999||t<last);}
    void sample(double t,const std::string& row){
        if(!due(t))return;
        if(rows&&t<last){stop();status="Saved: session time reset";return;}
        if(!rows)first=t;
        if(t-first>300){stop();status="Saved: 5 minute limit";return;}
        std::string line=row+"\n";
        if(gzwrite(file,line.data(),static_cast<unsigned>(line.size()))!=static_cast<int>(line.size())){stop();status="ERROR writing log";return;}
        last=t;++rows;
        if(rows%50==0&&gzflush(file,Z_SYNC_FLUSH)!=Z_OK){stop();status="ERROR flushing log";}
    }
};
struct SchoolOrbit {
    double radius,bearing,travel,slip,orbitRate;
};
static SchoolOrbit schoolOrbit(double x,double y,double heading,double vx,double vy,double cx,double cy){
    double dx=x-cx,dy=y-cy,r2=dx*dx+dy*dy;
    double wx=vx*std::cos(heading)-vy*std::sin(heading);
    double wy=vx*std::sin(heading)+vy*std::cos(heading);
    return {std::sqrt(r2),std::atan2(dy,dx),heading+std::atan2(vy,vx),std::atan2(vy,vx),r2>1e-6?(dx*wy-dy*wx)/r2:0};
}
