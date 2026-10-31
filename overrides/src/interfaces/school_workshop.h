#pragma once
#include <tgf.h>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>
struct SchoolWorkshopField {const char* path;const char* key;const char* unit;double low,high,fallback;};
static const SchoolWorkshopField schoolWorkshopFields[]={
{"Car","mass","kg",300,4000,1277.0},
{"Car","GC height","m",0.05,1.5,0.3},
{"Car","front-rear weight repartition","",0.1,0.9,0.53},
{"Car","front right-left weight repartition","",0.1,0.9,0.5},
{"Car","rear right-left weight repartition","",0.1,0.9,0.5},
{"Car","mass repartition coefficient","",0.1,2,0.7},
{"Front Right Wheel","stiffness","",1,60,15.0},
{"Front Right Wheel","dynamic friction","%",10,100,50.0},
{"Front Right Wheel","mu","",0.1,3,1.3},
{"Front Right Wheel","ypos","m",-1.5,1.5,-0.785},
{"Front Right Wheel","camber","deg",-15,15,-2.0},
{"Front Right Wheel","ride height","mm",30,300,110.0},
{"Front Right Wheel","tire width","m",0.1,0.4,0.245},
{"Front Right Wheel","rim diameter","m",0.25,0.65,0.4318},
{"Front Right Wheel","tire height-width ratio","",0.2,0.9,0.46},
{"Front Right Wheel","pressure","PSI",20,50,25.0},
{"Front Right Wheel","toe","deg",-3,3,-0.1},
{"Front Right Suspension","spring","lbs/in",100,5000,1400.0},
{"Front Right Suspension","slow bump","lbs/in/s",0,2000,310.0},
{"Front Right Suspension","slow rebound","lbs/in/s",0,2000,330.0},
{"Front Right Suspension","fast bump","lbs/in/s",0,2000,240.0},
{"Front Right Suspension","fast rebound","lbs/in/s",0,2000,250.0},
{"Front Right Suspension","bellcrank","",0.5,3,1.55},
{"Front Right Suspension","suspension course","m",0.03,0.5,0.24},
{"Front Left Wheel","stiffness","",1,60,15.0},
{"Front Left Wheel","dynamic friction","%",10,100,50.0},
{"Front Left Wheel","mu","",0.1,3,1.3},
{"Front Left Wheel","ypos","m",-1.5,1.5,0.785},
{"Front Left Wheel","camber","deg",-15,15,-2.0},
{"Front Left Wheel","ride height","mm",30,300,110.0},
{"Front Left Wheel","tire width","m",0.1,0.4,0.245},
{"Front Left Wheel","rim diameter","m",0.25,0.65,0.4318},
{"Front Left Wheel","tire height-width ratio","",0.2,0.9,0.46},
{"Front Left Wheel","pressure","PSI",20,50,25.0},
{"Front Left Wheel","toe","deg",-3,3,0.1},
{"Front Left Suspension","spring","lbs/in",100,5000,1400.0},
{"Front Left Suspension","slow bump","lbs/in/s",0,2000,310.0},
{"Front Left Suspension","slow rebound","lbs/in/s",0,2000,330.0},
{"Front Left Suspension","fast bump","lbs/in/s",0,2000,240.0},
{"Front Left Suspension","fast rebound","lbs/in/s",0,2000,250.0},
{"Front Left Suspension","bellcrank","",0.5,3,1.55},
{"Front Left Suspension","suspension course","m",0.03,0.5,0.24},
{"Front Axle","roll center height","m",0,1,0.4},
{"Front Anti-Roll Bar","spring","lbs/in",0,5000,0.0},
{"Rear Right Wheel","stiffness","",1,60,15.0},
{"Rear Right Wheel","dynamic friction","%",10,100,50.0},
{"Rear Right Wheel","mu","",0.1,3,1.3},
{"Rear Right Wheel","ypos","m",-1.5,1.5,-0.76},
{"Rear Right Wheel","camber","deg",-15,15,-2.0},
{"Rear Right Wheel","ride height","mm",30,300,110.0},
{"Rear Right Wheel","tire width","m",0.1,0.4,0.245},
{"Rear Right Wheel","rim diameter","m",0.25,0.65,0.4318},
{"Rear Right Wheel","tire height-width ratio","",0.2,0.9,0.46},
{"Rear Right Wheel","pressure","PSI",20,50,25.0},
{"Rear Right Wheel","toe","deg",-3,3,0.0},
{"Rear Right Suspension","spring","lbs/in",100,5000,1400.0},
{"Rear Right Suspension","slow bump","lbs/in/s",0,2000,320.0},
{"Rear Right Suspension","slow rebound","lbs/in/s",0,2000,300.0},
{"Rear Right Suspension","fast bump","lbs/in/s",0,2000,240.0},
{"Rear Right Suspension","fast rebound","lbs/in/s",0,2000,220.0},
{"Rear Right Suspension","bellcrank","",0.5,3,1.5},
{"Rear Right Suspension","suspension course","m",0.03,0.5,0.235},
{"Rear Left Wheel","stiffness","",1,60,15.0},
{"Rear Left Wheel","dynamic friction","%",10,100,50.0},
{"Rear Left Wheel","mu","",0.1,3,1.3},
{"Rear Left Wheel","ypos","m",-1.5,1.5,0.76},
{"Rear Left Wheel","camber","deg",-15,15,-2.0},
{"Rear Left Wheel","ride height","mm",30,300,110.0},
{"Rear Left Wheel","tire width","m",0.1,0.4,0.245},
{"Rear Left Wheel","rim diameter","m",0.25,0.65,0.4318},
{"Rear Left Wheel","tire height-width ratio","",0.2,0.9,0.46},
{"Rear Left Wheel","pressure","PSI",20,50,25.0},
{"Rear Left Wheel","toe","deg",-3,3,0.0},
{"Rear Left Suspension","spring","lbs/in",100,5000,1400.0},
{"Rear Left Suspension","slow bump","lbs/in/s",0,2000,320.0},
{"Rear Left Suspension","slow rebound","lbs/in/s",0,2000,300.0},
{"Rear Left Suspension","fast bump","lbs/in/s",0,2000,240.0},
{"Rear Left Suspension","fast rebound","lbs/in/s",0,2000,220.0},
{"Rear Left Suspension","bellcrank","",0.5,3,1.5},
{"Rear Left Suspension","suspension course","m",0.03,0.5,0.235},
{"Rear Axle","roll center height","m",0,1,0.4},
{"Rear Anti-Roll Bar","spring","lbs/in",0,5000,0.0},
{"Engine","revs limiter","rpm",1500,8000,7500.0},
{"Engine/data points/1","Tq","N.m",0,1000,180.0},
{"Engine/data points/2","Tq","N.m",0,1000,200.0},
{"Engine/data points/3","Tq","N.m",0,1000,237.0},
{"Engine/data points/4","Tq","N.m",0,1000,269.0},
{"Engine/data points/5","Tq","N.m",0,1000,295.0},
{"Engine/data points/6","Tq","N.m",0,1000,353.0},
{"Engine/data points/7","Tq","N.m",0,1000,370.0},
{"Engine/data points/8","Tq","N.m",0,1000,387.0},
{"Engine/data points/9","Tq","N.m",0,1000,409.0},
{"Engine/data points/10","Tq","N.m",0,1000,419.0},
{"Engine/data points/11","Tq","N.m",0,1000,425.0},
{"Engine/data points/12","Tq","N.m",0,1000,421.0},
{"Engine/data points/13","Tq","N.m",0,1000,409.0},
{"Engine/data points/14","Tq","N.m",0,1000,405.0},
{"Engine/data points/15","Tq","N.m",0,1000,384.0},
{"Engine/data points/16","Tq","N.m",0,1000,292.0},
{"Engine/data points/17","Tq","N.m",0,1000,143.0},
{"Gearbox/gears/1","ratio","",0.3,6,3.79},
{"Gearbox/gears/2","ratio","",0.3,6,2.32},
{"Gearbox/gears/3","ratio","",0.3,6,1.624},
{"Gearbox/gears/4","ratio","",0.3,6,1.27},
{"Gearbox/gears/5","ratio","",0.3,6,1.0},
{"Gearbox/gears/6","ratio","",0.3,6,0.79},
{"Rear Differential","ratio","",1,7,3.538},
{"Rear Differential","max slip bias","",0,1,0.5},
{"Rear Differential","locking input torque","N.m",10,2000,300}};
inline void schoolApplyWorkshop(tCarElt* car){
 if(car->_driverType!=RM_DRV_HUMAN || strcmp(car->_carName,"sc-kanagawa-z35gts"))return;
 void* p=GfParmReadFileLocal("workshop-active.xml",GFPARM_RMODE_REREAD,false);
 if(!p)return;
 std::vector<std::pair<const SchoolWorkshopField*,double>> pending;
 bool valid=true;
 if(GfParmListSeekFirst(p,"Values")==0)do{
  const std::string row=std::string("Values/")+GfParmListGetCurEltName(p,"Values");
  const char* path=GfParmGetStr(p,row.c_str(),"path","");
  const char* key=GfParmGetStr(p,row.c_str(),"key","");
  const char* unit=GfParmGetStr(p,row.c_str(),"unit","");
  const double v=GfParmGetNum(p,row.c_str(),"value",nullptr,NAN);
  const SchoolWorkshopField* match=nullptr;
  for(const auto& f:schoolWorkshopFields)if(!strcmp(path,f.path)&&!strcmp(key,f.key)&&!strcmp(unit,f.unit)&&std::isfinite(v)&&v>=f.low&&v<=f.high){match=&f;break;}
  if(!match){valid=false;break;}
  for(const auto& entry:pending)if(entry.first==match)valid=false;
  pending.push_back({match,v});
 }while(GfParmListSeekNext(p,"Values")==0);
 if(valid){
  for(const auto& entry:pending){const auto& f=*entry.first;const double v=entry.second;
   GfParmSetNum(car->_carHandle,f.path,f.key,f.unit[0]?f.unit:nullptr,v,v,v);
  }
  GfParmSetStr(car->_carHandle,"Drift School Workshop","preset","workshop-active.xml");
  GfLogInfo("Workshop: applied %u validated native fields\n",unsigned(pending.size()));
 }else GfLogWarning("Workshop: rejected invalid preset; no fields applied\n");
 GfParmReleaseHandle(p);
}
