#pragma once
// Observation only; the physics module uses serial per-car updates.
struct SchoolTireProbe { bool valid=false; double alpha=0,sx=0,sy=0,load=0,rawFt=0,rawFn=0,usedFt=0,usedFn=0,spin=0,dt=0,vx=0,vy=0,x=0,y=0; };
inline SchoolTireProbe* schoolTireProbe(int car,int wheel) {
    static SchoolTireProbe probes[256][4];
    return car>=0&&car<256&&wheel>=0&&wheel<4?&probes[car][wheel]:nullptr;
}
