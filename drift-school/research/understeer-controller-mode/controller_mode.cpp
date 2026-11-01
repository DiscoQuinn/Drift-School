#include "../../../overrides/src/libs/robottools/school_leading.h"
#include <cstdio>
int main(){school::LeadingInput in;in.analog=true;in.lock=3.141592653589793/4;in.wheelbase=2.64;in.track=-1.57;in.ackermannGap=4.5*3.141592653589793/180;in.gain=1;in.responseMs=60;in.trimDegrees=5;
in.right.vx=26.62469;in.right.vy=-12.34455;in.right.load=4574.80273;in.right.valid=true;in.right.toe=-0.1*3.141592653589793/180;
in.left.vx=25.89075;in.left.vy=-12.34455;in.left.load=1341.28296;in.left.valid=true;in.left.toe=0.1*3.141592653589793/180;
in.input=0.3702;in.forwardSpeed=26.258;
for(double beta:{0.,8.,14.,20.,26.}){school::SteeringState state;state.angle=-22*3.141592653589793/180;in.bodySlip=beta*3.141592653589793/180;school::LeadingDiagnostic diag;for(int i=0;i<3000;++i)diag=school::stepLeading(state,in,.001);printf("body_deg=%.1f blend=%.5f road_deg=%.5f steer_deg=%.5f trim_deg=%.5f\n",beta,diag.blend,diag.road*180/3.141592653589793,state.angle*180/3.141592653589793,diag.trim*180/3.141592653589793);}}
