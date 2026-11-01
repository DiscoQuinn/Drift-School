#include "../../../overrides/src/libs/robottools/school_continuous.h"
#include <cstdio>
int main(){school::LeadingInput in;in.analog=true;in.lock=3.141592653589793/4;in.wheelbase=2.64;in.track=-1.57;in.ackermannGap=4.5*3.141592653589793/180;in.gain=1;in.responseMs=60;in.trimDegrees=5;
in.right.vx=26.62469;in.right.vy=-12.34455;in.right.load=4574.80273;in.right.valid=true;in.right.toe=-0.1*3.141592653589793/180;
in.left.vx=25.89075;in.left.vy=-12.34455;in.left.load=1341.28296;in.left.valid=true;in.left.toe=0.1*3.141592653589793/180;
in.input=0.3702;in.forwardSpeed=26.258;
printf("synthetic_body_deg,original_steer_deg,new_steer_deg,new_offset_deg,new_road_deg\n");
for(double beta:{0.,8.,14.,20.,26.}){
 school::SteeringState original,continuous;
 original.angle=continuous.angle=-22*3.141592653589793/180;
 in.bodySlip=beta*3.141592653589793/180;
 school::ContinuousDiagnostic d;
 for(int i=0;i<3000;++i){school::stepLeading(original,in,.001);d=school::stepContinuous(continuous,in,.001);}
 printf("%.1f,%.5f,%.5f,%.5f,%.5f\n",beta,original.angle*180/3.141592653589793,continuous.angle*180/3.141592653589793,d.offset*180/3.141592653589793,d.baseline*180/3.141592653589793);
}}
