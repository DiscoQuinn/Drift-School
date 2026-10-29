#include "../../overrides/src/modules/userinterface/legacymenu/racescreens/school_log.h"
#include <cassert>
#include "../../overrides/src/interfaces/school_orbit.h"
#include <fstream>
static bool near(double a,double b){return std::fabs(a-b)<1e-7;}
int main(){
 const double pi=3.141592653589793;
 auto o=schoolOrbit(850,200,pi/2+.3,10*std::cos(-.3),10*std::sin(-.3),800,200);
 assert(near(o.radius,50)&&near(o.travel,pi/2)&&near(o.slip,-.3)&&near(o.orbitRate,.2));
 auto mirror=schoolOrbit(850,200,-pi/2-.3,10*std::cos(.3),10*std::sin(.3),800,200);
 assert(near(mirror.orbitRate,-.2)&&near(mirror.slip,.3));
 auto center=schoolOrbit(800,200,0,0,0,800,200);assert(near(center.orbitRate,0));
 SchoolLog log;assert(!log.start("/nonexistent/drift-test/a.gz","# meta","sim_s,value"));
 assert(log.start("school-recording-test.csv.gz","# test","sim_s,value"));
 assert(log.due(0));log.sample(0,"0,42");assert(!log.due(0)&&!log.due(.005));
 assert(log.due(.02));log.sample(.02,".02,43");
 // A skipped frame is not interpolated or backfilled.
 log.sample(.1,".1,44");assert(!log.due(.1));log.stop();assert(!log.active());
 gzFile f=gzopen("school-recording-test.csv.gz","rb");assert(f);char buf[1024]={};int n=gzread(f,buf,1023);assert(n>0);assert(gzclose(f)==Z_OK);
 assert(std::string(buf)=="# test\nsim_s,value\n0,42\n.02,43\n.1,44\n");
 assert(log.start("school-recording-test.csv.gz","# new","a"));log.sample(10,"10");log.sample(9,"9");assert(!log.active());
 assert(log.start("school-recording-test.csv.gz","# limit","a"));log.sample(0,"0");log.sample(301,"301");assert(!log.active());
 std::remove("school-recording-test.csv.gz");
}
