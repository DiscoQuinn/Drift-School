#include <filesystem>
#include <string>
#include <algorithm>
#include <vector>
struct tCarElt {
    double _pos_Z=.4,_roll=.02,_pitch=.03,_posMat[4][4]={};
    double _wheelSpinVel(int)const{return 42;}
    double _wheelFz(int)const{return 3000;}
    double _pos_X=1,_pos_Y=2,_yaw=0,_speed_x=15,_speed_y=4,_accelCmd=.3,_brakeCmd=.1;
    double _steerCmd=.2,_yaw_rate=.4,_enginerpm=300,_clutchCmd=1;
    int _gear=2,_ebrakeCmd=1;
    struct {
        struct {struct {double x=0,y=0,z=0,ax=0,ay=0,az=.23;} relPos;} wheel[4];
        double schoolThrottleMapped=.6,schoolBrakeInput=.2,schoolSteerInput=-.5,schoolClutchInput=0;
        unsigned schoolClutchPresses=0,schoolClutchReleases=0,schoolHandbrakePresses=1,schoolHandbrakeReleases=0;
        int schoolHandbrakeDown=1;
    } priv;
};
const char* GfLocalDir(){return "coach-test/";}
void GfDirCreate(const char* p){std::filesystem::create_directories(p);}
bool GfFileExists(const char* p){return std::filesystem::exists(p);}
#include <school_coach_progress.h>
#include <school_demo.h>
int main(){
    tCarElt car;
    auto& log=schoolDonut::session;
    log.sample(2,car);
    car.priv.schoolClutchInput=1; ++car.priv.schoolClutchPresses;
    log.sample(2.003,car);
    car.priv.schoolClutchInput=0; ++car.priv.schoolClutchReleases;
    car.priv.schoolHandbrakeDown=car._ebrakeCmd=0; ++car.priv.schoolHandbrakeReleases;
    log.sample(2.006,car);
    log.result("Manji","0/10 - Spin"); log.close();
    if(log.failed) return 1;
    for(auto& e:std::filesystem::directory_iterator("coach-test/telemetry")){
        std::ifstream file(e.path());std::string line;std::vector<std::string> lines;
        while(std::getline(file,line)) lines.push_back(line);
        if(lines.size()!=6 || lines.back().find("0/10 - Spin")==std::string::npos) return 2;
        for(int i=1;i<=4;++i) if(std::count(lines[i].begin(),lines[i].end(),',')!=70) return 3;
        if(lines[2].find("0.60000,0.20000,-0.50000,0.00000,1.00000,0,1,0,0,1,0")==std::string::npos) return 4;
        if(lines[3].find(",1,1,1,0,1,0")==std::string::npos || lines[4].find(",0,0,1,1,1,1")==std::string::npos) return 5;
    }
    std::stringstream tape;
    tape<<"# V43 school-skidpad; layout=fork-1;\n";
    schoolDonut::writeHeader(tape);
    car._pos_X=790;car._pos_Y=78;
    for(int i=0;i<=200;i++){
        car._yaw=i<100?3.14:-3.14;
        car._posMat[3][0]=790+i*.01;
        car.priv.wheel[0].relPos.ay=i*.42;
        schoolDonut::writeSample(tape,i*.01,car);
    }
    schoolDemo::Clip clip;
    if(!clip.recording(tape))return 6;
    auto f=clip.at(.995);
    if(std::abs(f.yaw-schoolDemo::pi)>.001||std::abs(f.wheel[0].rotation-41.79)>.001||
       std::abs(f.wheel[0].angle-.23)>.001||f.steer!=-.5||f.gear!=2||
       std::abs(f.pose[3][0]-790.995)>.001||f.wheel[0].load!=3000)return 7;
    for(int i=0;i<5;i++){
        auto p=schoolCampus::world(i,775,185,.77);
        auto q=schoolCampus::local(i,p.x,p.y,p.h);
        if(std::abs(q.x-775)+std::abs(q.y-185)+std::abs(q.h-.77)>1e-8)return 8;
    }
    return 0;
}
