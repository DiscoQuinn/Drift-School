#include "../../overrides/src/libs/robottools/school_leading.h"
#include <cassert>
#include <cstdio>
int main() {
 const double rad=3.14159265358979323846/180,base=2.64,track=-1.57,lock=45*rad;
 const double gap=school::driftAckermannGap("sc-kanagawa-z35gts");
 assert(std::fabs(gap/rad-4.5)<1e-12);
 assert(school::driftAckermannGap("other-car")==-1);
 assert(school::driftAckermannGap(nullptr)==-1);
 assert(std::fabs((lock-school::ackermannOther(lock,base,track,lock,gap))/rad-4.5)<1e-10);
 // Existing toe is +0.1deg left/-0.1deg right: measured gap is 4.7deg.
 const double fl=school::linkedWheel(lock,1,base,track,lock,gap)+.1*rad;
 const double fr=school::linkedWheel(lock,0,base,track,lock,gap)-.1*rad;
 assert(std::fabs((fl-fr)/rad-4.7)<1e-10);
 for(double g:{-1.,gap,0.}) {
  school::LeadingInput in;in.wheelbase=base;in.track=track;in.lock=lock;in.ackermannGap=g;
  double previous[2]={-10,-10};
  for(int k=-1000;k<=1000;++k) {
   const double a=lock*k/1000;
   for(int wheel=0;wheel<2;++wheel) {
    const double heading=school::linkedWheel(a,wheel,base,track,lock,g);
    assert(std::isfinite(heading)&&std::fabs(heading)<=lock+1e-12);
    assert(heading>=previous[wheel]-1e-12);previous[wheel]=heading;
    assert(std::fabs(school::inverseWheel(heading,wheel,in)-a)<1e-8);
    assert(std::fabs(heading+school::linkedWheel(-a,1-wheel,base,track,lock,g))<1e-12);
   }
   const double difference=std::fabs(school::linkedWheel(a,0,base,track,lock,g)-school::linkedWheel(a,1,base,track,lock,g));
   if(g>=0)assert(difference<=g+1e-12);
   if(g==0)assert(difference<1e-12);
   if(g<0) {
    const double t=std::fabs(std::tan(a));
    assert(std::fabs(school::ackermannOther(a,base,track,lock,g)-std::atan2(base*t,base-t*track))<1e-12);
   }
  }
 }
 for(double degrees:{10.,20.,30.,45.}) {
  const double a=degrees*rad;
  printf("primary %.1f other %.3f nominal gap %.3f deg\n",degrees,school::ackermannOther(a,base,track,lock,gap)/rad,(a-school::ackermannOther(a,base,track,lock,gap))/rad);
 }
 puts("Shared linkage/inverse: full lock, toe, symmetry, continuity, stock, parallel and reduced checks passed.");
}
