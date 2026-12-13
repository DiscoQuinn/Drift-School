#pragma once
#include <school_log_format.h>
#include "school_tire_probe.h"
extern double Tair;
tdble SchoolEffectiveYawInverse(const tCar* car);
static void schoolCapturePhysics(tCar* car,double time){
    double ref[3];unsigned ticket=GfSchoolTraceDue(car->carElt->index,time,ref);if(!ticket)return;
    static double last[256]={};static unsigned lastTicket[256]={};int index=car->carElt->index;if(index<0||index>=256)return;
    double dt=lastTicket[index]==ticket&&time>last[index]?time-last[index]:0;last[index]=time;lastTicket[index]=ticket;
    const tdble inverseYawInertia = SchoolEffectiveYawInverse(car);
    std::ostringstream out;out.imbue(std::locale::classic());out<<std::fixed<<std::setprecision(5);
    out<<schoolLogPublicRow(car->carElt,time,dt,ref)<<','<<Tair-273.15<<','<<car->transmission.clutch.transferValue<<','<<(inverseYawInertia>0?1/inverseYawInertia:0)<<','<<(car->options->tyre_temperature&&(car->features&FEAT_TIRETEMPDEG))<<','<<car->transmission.differential[TRANS_REAR_DIFF].in.Tq<<','<<car->engine.Tq;
    const char* sections[]={SECT_FRNTRGTWHEEL,SECT_FRNTLFTWHEEL,SECT_REARRGTWHEEL,SECT_REARLFTWHEEL};
    for(int i=0;i<4;++i){const auto& w=car->wheel[i];double effective=w.I+car->axle[i/2].I/2;
        if((i>=2&&car->transmission.type==TRANS_RWD)||(i<2&&car->transmission.type==TRANS_FWD))effective=w.in.I;
        else if(car->transmission.type==TRANS_4WD)effective=w.in.I;
        out<<','<<GfParmGetNum(car->params,sections[i],PRM_TIREWIDTH,"m",0)<<','<<w.radius<<','<<w.I<<','<<effective<<','<<w.brake.Tq<<','<<w.in.Tq<<','<<w.spinTq<<','<<car->carElt->priv.wheel[i].schoolAppliedGrip<<','<<w.currentWear<<','<<w.currentGraining<<','<<(w.trkPos.seg?w.trkPos.seg->surface->kFriction:0);
    }
    const auto& p=car->carElt->priv;
    out<<','<<GfSchoolSetting(7)<<','<<GfSchoolSetting(8)<<','<<p.schoolThrottleRawAxis<<','<<p.schoolThrottleCalibrated<<','<<p.schoolThrottleMapped<<','<<p.schoolThrottleSensitivity<<','<<p.schoolThrottleGain<<','<<p.schoolThrottleAxisValid;
    for(int i=0;i<4;++i)out<<','<<p.wheel[i].schoolGripTempK<<','<<p.wheel[i].schoolThermalGrip;
    out<<','<<GfSchoolSteeringDiagnostic(6)<<','<<GfSchoolSteeringDiagnostic(7);
    const auto& diff=car->transmission.differential[TRANS_REAR_DIFF];
    out<<','<<diff.type<<','<<diff.lockInputTq<<','<<diff.dSlipMax<<','<<car->transmission.curI<<','<<car->fuel<<','<<car->features;
    for(int i=0;i<4;++i){const auto* q=schoolTireProbe(index,i);SchoolTireProbe empty;const auto& z=q?*q:empty;
        out<<','<<z.valid<<','<<z.dt<<','<<z.alpha<<','<<z.sx<<','<<z.sy<<','<<z.load<<','<<z.rawFt<<','<<z.rawFn<<','<<z.usedFt<<','<<z.usedFn<<','<<z.spin<<','<<car->wheel[i].spinVel<<','<<z.vx<<','<<z.vy<<','<<z.x<<','<<z.y;
    }
    for(unsigned i=0;i<8;++i)out<<','<<GfSchoolSteeringDetail(i);
    schoolInputs::append(out,*car->carElt);
    GfSchoolTracePush(ticket,index,time,out.str().c_str());
}
