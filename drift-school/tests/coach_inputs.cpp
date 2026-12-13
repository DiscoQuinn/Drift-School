#include <filesystem>
#include <string>
#include <algorithm>
#include <vector>
struct tCarElt {
    double _pos_X=1,_pos_Y=2,_yaw=0,_speed_x=15,_speed_y=4,_accelCmd=.3,_brakeCmd=.1;
    double _steerCmd=.2,_yaw_rate=.4,_enginerpm=300,_clutchCmd=1;
    int _gear=2,_ebrakeCmd=1;
    struct {
        double schoolThrottleMapped=.6,schoolBrakeInput=.2,schoolSteerInput=-.5,schoolClutchInput=0;
        unsigned schoolClutchPresses=0,schoolClutchReleases=0,schoolHandbrakePresses=1,schoolHandbrakeReleases=0;
        int schoolHandbrakeDown=1;
    } priv;
};
const char* GfLocalDir(){return "coach-test/";}
void GfDirCreate(const char* p){std::filesystem::create_directories(p);}
bool GfFileExists(const char* p){return std::filesystem::exists(p);}
#include <school_coach_progress.h>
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
        for(int i=1;i<=4;++i) if(std::count(lines[i].begin(),lines[i].end(),',')!=23) return 3;
        if(lines[2].find("0.60000,0.20000,-0.50000,0.00000,1.00000,0,1,0,0,1,0")==std::string::npos) return 4;
        if(lines[3].find(",1,1,1,0,1,0")==std::string::npos || lines[4].find(",0,0,1,1,1,1")==std::string::npos) return 5;
    }
    return 0;
}
