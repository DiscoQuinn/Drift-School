#pragma once
#include "school_log.h"
#include <SDL.h>
static SchoolLog schoolLog;
static void* schoolLogScreen=nullptr;
static int schoolLogStatus=-1,schoolLogReference=-1,schoolLogButton=-1,schoolLogTires=-1;
static unsigned schoolLogSerial=0;
static const tCarElt* schoolLogPlayer(){
    const auto* s=LmRaceEngine().outData()->s;
    if(s)for(int i=0;i<s->_ncars;++i)if(s->cars[i]->_driverType==RM_DRV_HUMAN)return s->cars[i];
    return nullptr;
}
#include <school_log_format.h>
static void schoolLogCapture(const tCarElt*,double){
    double t;char row[16384];
    while(GfSchoolTracePop(&t,row,sizeof(row))){if(row[0]=='#')schoolLog.note(row);else schoolLog.sample(t,row);}
    if(!schoolLog.active())GfSchoolTraceConfigure(false,-1,0,0,0);
}
static void schoolLogStop(){
    GfSchoolTraceConfigure(false,-1,0,0,0);schoolLogCapture(nullptr,0);
    schoolLog.note("# dropped_physics_samples="+std::to_string(GfSchoolTraceDropped()));schoolLog.stop();
}
static void schoolLogRefresh(){
    GfuiLabelSetText(schoolLogScreen,schoolLogStatus,schoolLog.status.c_str());
    char b[180];snprintf(b,sizeof(b),"Center %.1f, %.1f m / target radius %.0f m",schoolLog.referenceX,schoolLog.referenceY,schoolLog.targetRadius);
    GfuiLabelSetText(schoolLogScreen,schoolLogReference,b);
    GfuiButtonSetText(schoolLogScreen,schoolLogButton,schoolLog.active()?"Stop and save recording":"Start recording");
    if(const auto* c=schoolLogPlayer()){
        snprintf(b,sizeof(b),"Runtime tires F %.0f / R %.0f mm",1000*GfParmGetNum(c->_carHandle,SECT_FRNTRGTWHEEL,PRM_TIREWIDTH,"m",0),1000*GfParmGetNum(c->_carHandle,SECT_REARRGTWHEEL,PRM_TIREWIDTH,"m",0));
        GfuiLabelSetText(schoolLogScreen,schoolLogTires,b);
    }
}
static void schoolLogToggle(void*){
    if(schoolLog.active())schoolLogStop();
    else if(const auto* c=schoolLogPlayer()){
        const auto* re=LmRaceEngine().outData();
        std::string dir=std::string(GfLocalDir())+"telemetry/";GfDirCreate(dir.c_str());
        char name[100];snprintf(name,sizeof(name),"drift-v24-%lld-%u.csv.gz",static_cast<long long>(std::time(nullptr)),++schoolLogSerial);
        std::ostringstream m;m.imbue(std::locale::classic());
        m<<"# Drift School v24 schema 6; physics snapshots; 100Hz simulation time; NO interpolated samples\n# car="<<c->_carName<<"; track="<<(re->track?re->track->internalname:"unknown")<<"; reference_x_m="<<schoolLog.referenceX<<"; reference_y_m="<<schoolLog.referenceY<<"; target_radius_m="<<schoolLog.targetRadius<<"\n# local x forward y left; headings world CCW; drift=travel minus body; helper0 road deg,1 FL share,2 mixed deg,3 command deg,4 deg/s,5 player; settings in Test Settings order\n# invalid contact wheel data retained: inspect contact flag; travel_valid=0 near standstill; wrapped angles must be unwrapped for plots";
        m<<"\n# v15: setting2 is slide trim limit degrees (not priority); slide_control_blend 0 ordinary/1 trim; player_trim_deg is rate-limited requested offset before blend/lock clipping; slide engagement 8-20 body-slip deg, forward 3-6 m/s, 120ms mode blend";
        m<<"\n# thermal modes 0 normal,1 fixed,2 bypass; grip_temp_K=0 means inactive; grip_factor is multiplier used by current force step; actual temps still simulated; school human wear/graining/failure disabled";
        m<<"\n# throttle raw_axis device units; calibrated=abs normalized axis before exponent/gain; mapped=after curve before driver interventions; throttle column=final command; axis_valid=0 outside supported joystick-axis inputs";
        m<<"\n# v13_linkage: human Z35 nominal full-lock difference 4.5deg; existing toe retained; other cars stock";
        m<<"\n# v24 steering modes:0 V23 ORIGINAL,1 NEW CONTINUOUS,2 DIRECT,3 legacy input bypass. New stick requests deadzone-remapped input*lock offset at all body angles; new has no slide blend. player_trim_deg contains offset in new modes; setting2 applies only to ORIGINAL. Road reference is a controller aid, not physical caster. Added steering details are latest driver-update state, not synchronous wheel-force substep.\n# steering_mode="<<GfSchoolSetting(11)<<"; restart-process default NEW; live comparison changes allowed only stopped";
        m<<"\n# config_source="<<(c->_carHandle&&GfParmGetFileName(c->_carHandle)?GfParmGetFileName(c->_carHandle):"unknown");
        std::string config;
        if(c->_carHandle)GfParmWriteString(c->_carHandle,config);
        std::istringstream lines(config);std::string line;
        while(std::getline(lines,line))m<<"\n# car_config "<<line;
        m<<"\n# v17 tire probes: last wheel-force pass; alpha radians; native sx braking-positive, sy=sin(alpha); raw/used Ft/Fn wheel-frame N; force spin before drivetrain, post spin after rotation. force_dt is physics step, not recording interval. Existing public body columns remain postintegration. probe_valid indicates captured pass, NOT ground contact.\n# v18 rear diff selectable OPEN/LSD/LOCKED; rear_diff_type is effective runtime enum; fuel_kg is native fuel state; no direct contact-patch deformation measured.";
        if(schoolLog.start(dir+name,m.str(),schoolLogColumns()))GfSchoolTraceConfigure(true,c->index,schoolLog.referenceX,schoolLog.referenceY,schoolLog.targetRadius);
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
