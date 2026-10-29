#pragma once
#include "school_log.h"
#include <SDL.h>
static SchoolLog schoolLog;
static void* schoolLogScreen=nullptr;
static int schoolLogStatus=-1,schoolLogReference=-1,schoolLogButton=-1;
static unsigned schoolLogSerial=0;
static const tCarElt* schoolLogPlayer(){
    const auto* s=LmRaceEngine().outData()->s;
    if(s)for(int i=0;i<s->_ncars;++i)if(s->cars[i]->_driverType==RM_DRV_HUMAN)return s->cars[i];
    return nullptr;
}
static std::string schoolLogColumns(){
    std::string h="sim_s,dt_s,x_m,y_m,body_heading_rad,travel_heading_rad,travel_valid,drift_rad,radius_m,radius_error_m,orbit_bearing_rad,orbit_rate_rad_s,vx_body_m_s,vy_body_m_s,yaw_rate_rad_s,yaw_accel_rad_s2,ax_body_m_s2,ay_body_m_s2,throttle,brake,handbrake,steer_cmd,gear,engine_rad_s,mask";
    for(int i=0;i<7;++i)h+=",setting"+std::to_string(i);
    for(int i=0;i<6;++i)h+=",helper"+std::to_string(i);
    const char* n[]={"FR","FL","RR","RL"};
    for(int i=0;i<4;++i)for(const char* f:{"angle_rad","vx_m_s","vy_m_s","contact","tread_m_s","road_along_m_s","slip_norm","slip_side","slip_accel","Fx_N","Fy_N","Fz_N","temp_K","aligning_Nm"})h+=","+std::string(n[i])+"_"+f;
    return h;
}
static double schoolLogLast=0;
static void schoolLogCapture(const tCarElt* c,double t){
    if(!c||!schoolLog.due(t))return;
    auto o=schoolOrbit(c->_pos_X,c->_pos_Y,c->_yaw,c->_speed_x,c->_speed_y,schoolLog.referenceX,schoolLog.referenceY);
    std::ostringstream out;out.imbue(std::locale::classic());out<<std::fixed<<std::setprecision(4);
    out<<t<<','<<(schoolLogLast?t-schoolLogLast:0)<<','<<c->_pos_X<<','<<c->_pos_Y<<','<<c->_yaw<<','<<o.travel<<','<<(c->_speed_x*c->_speed_x+c->_speed_y*c->_speed_y>.01)<<','<<o.slip<<','<<o.radius<<','<<o.radius-schoolLog.targetRadius<<','<<o.bearing<<','<<o.orbitRate<<','<<c->_speed_x<<','<<c->_speed_y<<','<<c->_yaw_rate<<','<<c->_DynGC.acc.az<<','<<c->_accel_x<<','<<c->_accel_y<<','<<c->_accelCmd<<','<<c->_brakeCmd<<','<<c->_ebrakeCmd<<','<<c->_steerCmd<<','<<c->_gear<<','<<c->_enginerpm<<','<<GfSchoolAssistMask();
    for(int i=0;i<7;++i)out<<','<<GfSchoolSetting(i);
    for(int i=0;i<6;++i)out<<','<<GfSchoolSteeringDiagnostic(i);
    for(int i=0;i<4;++i){const auto& w=c->priv.wheel[i];double a=w.relPos.az;
        out<<','<<a<<','<<w.contactVelocityX<<','<<w.contactVelocityY<<','<<w.contactValid<<','<<w.spinVel*c->_wheelRadius(i)<<','<<(w.contactVelocityX*std::cos(a)+w.contactVelocityY*std::sin(a))<<','<<w.slipNorm<<','<<w.slipSide<<','<<w.slipAccel<<','<<w.Fx<<','<<w.Fy<<','<<w.Fz<<','<<w.temp_mid<<','<<w.aligningMoment;
    }
    schoolLog.sample(t,out.str());schoolLogLast=t;
}
static void schoolLogRefresh(){
    GfuiLabelSetText(schoolLogScreen,schoolLogStatus,schoolLog.status.c_str());
    char b[180];snprintf(b,sizeof(b),"Center %.1f, %.1f m / target radius %.0f m",schoolLog.referenceX,schoolLog.referenceY,schoolLog.targetRadius);
    GfuiLabelSetText(schoolLogScreen,schoolLogReference,b);
    GfuiButtonSetText(schoolLogScreen,schoolLogButton,schoolLog.active()?"Stop and save recording":"Start recording");
}
static void schoolLogToggle(void*){
    if(schoolLog.active())schoolLog.stop();
    else if(const auto* c=schoolLogPlayer()){
        const auto* re=LmRaceEngine().outData();
        std::string dir=std::string(GfLocalDir())+"telemetry/";GfDirCreate(dir.c_str());
        char name[100];snprintf(name,sizeof(name),"drift-v10-%lld-%u.csv.gz",static_cast<long long>(std::time(nullptr)),++schoolLogSerial);
        std::ostringstream m;m.imbue(std::locale::classic());
        m<<"# Drift School v10 schema 1; public snapshots; max 50Hz simulation time; NO interpolated samples\n# car="<<c->_carName<<"; track="<<(re->track?re->track->internalname:"unknown")<<"; reference_x_m="<<schoolLog.referenceX<<"; reference_y_m="<<schoolLog.referenceY<<"; target_radius_m="<<schoolLog.targetRadius<<"\n# local x forward y left; headings world CCW; drift=travel minus body; helper0 road deg,1 FL share,2 mixed deg,3 command deg,4 deg/s,5 player; settings in Test Settings order\n# invalid contact wheel data retained: inspect contact flag; travel_valid=0 near standstill; wrapped angles must be unwrapped for plots";
        std::string config;
        if(c->_carHandle)GfParmWriteString(c->_carHandle,config);
        std::istringstream lines(config);std::string line;
        while(std::getline(lines,line))m<<"\n# car_config "<<line;
        schoolLog.start(dir+name,m.str(),schoolLogColumns());schoolLogLast=0;
    }
    schoolLogRefresh();
}
static void schoolLogCenter(void* v){
    if(schoolLog.active())return;
    if(v){schoolLog.referenceX=800;schoolLog.referenceY=200;}
    else if(const auto* c=schoolLogPlayer()){schoolLog.referenceX=c->_pos_X;schoolLog.referenceY=c->_pos_Y;}
    schoolLogRefresh();
}
static void schoolLogRadius(void*){
    if(schoolLog.active())return;
    const double r[]={25,50,75,100,150};unsigned i=0;while(i<5&&r[i]!=schoolLog.targetRadius)++i;schoolLog.targetRadius=r[(i+1)%5];schoolLogRefresh();
}
static void schoolLogOpenFolder(void*){
#ifdef _WIN32
    // SDL opens a file URL using the OS; no shell interpolation of profile paths.
    std::string path="file:///"+std::string(GfLocalDir())+"telemetry/";
    for(char& c:path)if(c=='\\')c='/';
    std::string url;const char* hex="0123456789ABCDEF";
    for(unsigned char c:path){if((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='/'||c==':'||c=='-'||c=='_'||c=='.')url+=c;else{url+='%';url+=hex[c>>4];url+=hex[c&15];}}
    SDL_OpenURL(url.c_str());
#endif
}
static void schoolLogReturn(void*){schoolClosePanel(nullptr);}
static void schoolLogOpen(void*){
    schoolPanelOpen=true;LmRaceEngine().stop();if(LegacyMenu::self().soundEngine())LegacyMenu::self().soundEngine()->mute(true);
    schoolLogRefresh();GfuiScreenActivate(schoolLogScreen);GfuiMouseShow();
}
