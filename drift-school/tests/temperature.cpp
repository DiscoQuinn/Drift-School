#include "../../overrides/src/interfaces/school_temperature.h"
#include <cassert>
#include <cstdio>
#include <algorithm>
// Reference expression from the pre-v14 wheel update, independent branch copy.
double original(double t,double air,double optimum){
 const double low=optimum-20,ratio=(t-air)/(air-low)*.125;
 double di=t<low?(t-low)/(low-air)+ratio:t<=optimum?(t-optimum)/(optimum-low)*.125:(t-optimum)/(optimum-air);
 return ((1-std::min(di*di,1.0))/4+3.0/4);
}
int main(){
 const double k=273.15;
 for(double air:{0.,20.,30.2})for(double opt:{70.,80.,100.})
 for(int c=0;c<=200;++c){
  double f=school::thermalGrip(c+k,air+k,opt+k);
  assert(std::isfinite(f)&&f>=.75&&f<=1);
  assert(std::fabs(f-original(c+k,air+k,opt+k))<1e-12);
 }
 assert(std::fabs(school::thermalGrip(80+k,30+k,80+k)-1)<1e-12);
 for(double actual:{30.,80.,120.,160.}) {
  const double thermal=school::thermalGrip(actual+k,30+k,80+k),wearGrain=.87;
  const double cached=thermal*wearGrain;
  assert(std::fabs(school::temperatureGripAdjustment(cached,thermal,1,false)-wearGrain)<1e-12);
  const double fixed=school::thermalGrip(100+k,30+k,80+k);
  assert(std::fabs(school::temperatureGripAdjustment(cached,thermal,fixed,false)-wearGrain*fixed)<1e-12);
  assert(school::temperatureGripAdjustment(.25,thermal,1,true)==.25);
 }
 puts("Thermal reference equivalence, fixed-temperature independence, bypass and worn-out preservation passed.");
}
