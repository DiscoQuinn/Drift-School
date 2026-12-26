#pragma once
#include <array>
#include <school_version.h>
#include <school_driver_inputs.h>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <locale>
#include <sstream>

namespace schoolDonut {
static void writeHeader(std::ostream& out)
{
    out << "sim_s,x_m,y_m,body_heading_rad,vx_body_m_s,vy_body_m_s,throttle,brake,steer_cmd,gear,handbrake,yaw_rate_rad_s,engine_rad_s"
        << schoolInputs::columns() << ",z_m,roll_rad,pitch_rad";
    for(int i=0;i<4;i++)for(int j=0;j<3;j++)out<<",pose_"<<i<<j;
    for(auto wheel:{"fr","fl","rr","rl"})
        for(auto field:{"x_m","y_m","z_m","camber_rad","rotation_rad","steer_rad","spin_rad_s","load_N"})
            out<<','<<wheel<<'_'<<field;
    out<<'\n';
}
static void writeSample(std::ostream& out,double elapsed,const tCarElt& c)
{
    out << elapsed << ',' << c._pos_X << ',' << c._pos_Y << ',' << c._yaw << ','
        << c._speed_x << ',' << c._speed_y << ',' << c._accelCmd << ',' << c._brakeCmd
        << ',' << c._steerCmd << ',' << c._gear << ',' << c._ebrakeCmd << ',' << c._yaw_rate
        << ',' << c._enginerpm;
    schoolInputs::append(out,c);
    out<<','<<c._pos_Z<<','<<c._roll<<','<<c._pitch;
    for(int i=0;i<4;i++)for(int j=0;j<3;j++)out<<','<<c._posMat[i][j];
    for(int i=0;i<4;i++){
        const auto& w=c.priv.wheel[i].relPos;
        out<<','<<w.x<<','<<w.y<<','<<w.z<<','<<w.ax<<','<<w.ay<<','<<w.az
           <<','<<c._wheelSpinVel(i)<<','<<c._wheelFz(i);
    }
    out << '\n';
}

// Capture once. The launcher maintains per-skill history outside the simulation loop.
// Open lazily so a cancelled toggle creates no file. Flush once per simulation second.
struct Session {
    std::ofstream file;
    std::string path,lastRun;
    double start=0,last=-1,flushed=0;
    unsigned edges=0;
    bool failed=false;
    void close() {
        if (file.is_open()) { file.close(); if (!file) failed=true; else if(!failed)lastRun=path; }
        file.clear();
        last=-1;
    }
    void sample(double now,const tCarElt& c) {
        if (failed || !std::isfinite(now)) return;
        if (now<last) close();
        const auto& p=c.priv;
        // The counters start at car creation and may already be nonzero on tap one.
        // Allow a closer sample when they change so a quick press and release is
        // visible even when the pedal ends up back at the same position.
        unsigned count=p.schoolClutchPresses+p.schoolClutchReleases+
                       p.schoolHandbrakePresses+p.schoolHandbrakeReleases;
        if (!file.is_open()) {
            const std::string dir=std::string(GfLocalDir())+"telemetry/";
            GfDirCreate(dir.c_str());
            const auto stamp=std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count();
            static unsigned serial=0;
            path=dir+"coach-session-"+std::to_string(stamp)+"-"+std::to_string(++serial)+".csv";
            file.open(path,std::ios::out|std::ios::app);
            if (!file) { failed=true; return; }
            file.imbue(std::locale::classic());
            file << std::fixed << std::setprecision(5)
                 << "# " SCHOOL_BUILD_VERSION " school-skidpad; layout=fork-1; input counters cumulative since car creation; clutch threshold 0.5\n";
            writeHeader(file);
            start=flushed=now;
        } else if (now-last<.0099 && count==edges) return;
        writeSample(file,now-start,c);
        edges=count; last=now;
        if (now-flushed>=1) { file.flush(); flushed=now; }
        if (!file) failed=true;
    }
    void result(const std::string& name,const std::string& verdict) {
        if (file.is_open() && !verdict.empty())
            file << "# at_s=" << last-start << " " << name << " " << verdict << std::endl;
    }
};
static Session session;

}
