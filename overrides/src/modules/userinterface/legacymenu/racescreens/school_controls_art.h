#pragma once
#include <cmath>
#include <algorithm>

// Compact 640 x 360 instrument canvas. Downward Y, positive angle clockwise.
// Geometry is shared by the driving HUD, Ride and the offline replay test.
namespace schoolControls {
constexpr double pi=3.141592653589793;
struct P {
    double x,y;
    P operator+(P b)const{return {x+b.x,y+b.y};}
    P operator-(P b)const{return {x-b.x,y-b.y};}
    P operator*(double t)const{return {x*t,y*t};}
};
struct C {double r,g,b;};
inline C mix(C a,C b,double t){return {a.r+(b.r-a.r)*t,a.g+(b.g-a.g)*t,a.b+(b.b-a.b)*t};}
constexpr C night{9,12,19},iron{48,55,66},silver{178,188,196},shine{249,248,239},gold{255,204,35};
inline double clamp(double t){return std::max(0.,std::min(1.,t));}
inline P rot(P p,double a){return {p.x*std::cos(a)-p.y*std::sin(a),p.x*std::sin(a)+p.y*std::cos(a)};}
inline void vertex(P p,C c){glColor3f(float(c.r/255),float(c.g/255),float(c.b/255));glVertex2f(float(p.x),float(p.y));}
inline void quad(P a,P b,P c,P d,C top,C bottom){
    vertex(a,top);vertex(b,top);vertex(c,bottom);
    vertex(a,top);vertex(c,bottom);vertex(d,bottom);
}
inline void disk(P o,double radius,C mid,C edge,int n=16){
    P prev={o.x+radius,o.y};
    for(int j=1;j<=n;j++){
        P k=o+rot({radius,0},2*pi*j/n);
        vertex(o,mid);vertex(prev,edge);vertex(k,edge);prev=k;
    }
}
inline void bolt(P p){
    disk(p,14,iron,night);disk(p,10,shine,silver);disk(p,6,night,iron,6);
}
inline void pedal(int i,double value,C accent){
    const P pivot={108.+121*i-(i==2?10.:0.),67.+27*i};
    const double t=clamp(value),w=i==2?22:i==1?35:31,h=i==2?51:31;
    // A hanging pedal swings away from the driver about its upper pin.
    // Rotate the complete bent arm as a rigid unit around the upper bolt.
    const double angle=-(i==0?.28:i==1?.18:.20)*t;
    auto arm=[&](P p){return pivot+rot(p,angle);};
    const P foot=arm({-55,131});
    P last={0,0};
    for(P end:{P{-14,86},P{-55,131}}){
        P v=end-last;
        P n=P{v.y,-v.x}*(9./std::sqrt(v.x*v.x+v.y*v.y));
        auto band=[&](double l,double r,C a,C b){
            quad(arm(last+n*l),arm(end+n*l),arm(end+n*r),arm(last+n*r),a,b);
        };
        band(-1,1,shine,iron);
        band(-.77,.82,iron,night);
        band(.82,1,silver,iron);
        if(last.y>0)disk(arm(last),8,iron,night);
        last=end;
    }
    bolt(pivot);
    auto at=[&](double x,double y){return foot+rot({x-.30*y,.16*x+y},angle);};
    auto strip=[&](double a,double b,double width,C l,C r){
        quad(at(-width,a),at(width,a),at(width,b),at(-width,b),l,r);
    };
    P depth={7,-4};
    quad(at(-w,-h),at(-w,-h)+depth,at(w,-h)+depth,at(w,-h),silver,iron);
    quad(at(w,-h),at(w,-h)+depth,at(w,h)+depth,at(w,h),iron,night);
    strip(-h+2,h+5,w,iron,night);
    strip(h+5,h+8,w-3,iron,night);
    strip(-h,-h+4,w-2,shine,silver);
    strip(-h+4,h-4,w,silver,shine);
    strip(h-4,h+2,w-1,accent,mix(accent,night,.2));
    strip(h+2,h+4,w-3,accent,mix(accent,night,.48));
    // Colour increases up the face with travel, retaining a coloured toe at rest.
    if(t>0)strip(h-4-(2*h-8)*t,h-4,w,mix(shine,accent,.74),accent);
    int nx=i==2?2:3,ny=i==2?5:3;
    for(int a=0;a<nx;a++)for(int b=0;b<ny;b++){
        P p=at((w-13)*(2.*a/(nx-1)-1),(h-13)*(2.*b/(ny-1)-1)-2);
        disk(p+P{0,1},5.8,silver,shine,10);disk(p,5.3,iron,night,10);
    }
}
inline void handbrake(double pull){
    P o={377,315};
    const double a=-.085-.245*clamp(pull);
    auto at=[&](double x,double y){return o+rot({x,y},a);};
    auto strip=[&](double x,double end,double y,double z,C c,C d){
        quad(at(x,y),at(end,y),at(end,z),at(x,z),c,d);
    };
    quad({354,289},{396,290},{415,340},{341,334},iron,night);
    quad({341,334},{415,340},{398,348},{326,342},silver,iron);
    quad(at(0,-9),at(42,-26),at(42,-9),at(0,9),silver,iron);
    strip(41,213,-26,-9,silver,night);
    strip(41,105,-24,-12,iron,night);
    strip(200,226,-26,-10,shine,iron);
    strip(96,206,-35,-27,silver,iron);
    strip(96,206,-28,-1,iron,night);
    strip(96,103,-36,-1,gold,{168,99,10});
    strip(200,206,-36,-1,gold,{168,99,10});
    for(int i=110;i<195;i+=8)strip(i,i+4,-30,-28,silver,iron);
    strip(105,199,-7,-6,silver,iron);
    for(int j=109;j<196;j+=7)strip(j,j+4,-9,-7,gold,iron);
    bolt(o);
}
inline void wheel(double steer,double input){
    P o={480,121};
    const double angle=-std::max(-1.,std::min(1.,steer))*2.5*pi;
    auto plane=[&](P v){return o+P{v.x*.90-v.y*.22,v.x*.13+v.y*.965};};
    // Thin brushed alloy spokes with a flared root and round-ended slots.
    for(double a:{angle+pi/2,angle+.095,angle+pi-.095}){
        auto p=[&](double x,double y){return plane(rot({x,y},a));};
        double X[]={12,25,36,49,71,81,94},Y[]={23,16,12,10,9,11,16};
        for(int j=1;j<7;j++){
            double x=X[j-1],u=X[j],y=Y[j-1],v=Y[j];
            quad(p(x,-y),p(u,-v),p(u,v),p(x,y),shine,{143,153,163});
            quad(p(x,y-1.7),p(u,v-1.7),p(u,v+1),p(x,y+1),silver,iron);
        }
        for(double r:{4.7,3.6}){
            C c=r>4?shine:night;
            quad(p(42,-r),p(68,-r),p(68,r),p(42,r),c,c);
            for(double x:{42.,68.})for(int j=0;j<20;j++){
                vertex(p(x,0),c);
                for(int k:{j,j+1})vertex(p(x+r*cos(k*pi/10),r*sin(k*pi/10)),c);
            }
        }
    }
    // The alignment band turns in the wheel plane before perspective projection.
    const double radii[]={82,84,90,98,104,107,109};
    const C leather[]={silver,night,iron,{78,85,93},iron,night,silver};
    const int n=96;
    P last=rot({0,-1},angle-pi);
    for(int i=1;i<=n;i++){
        P next=rot({0,-1},angle-pi+2*pi*i/n);
        bool stripe=i==n/2||i==n/2+1;
        for(int k=0;k<6;k++){
            C c=stripe?gold:leather[k],d=stripe?gold:leather[k+1];
            quad(plane(last*radii[k]),plane(next*radii[k]),plane(next*radii[k+1]),plane(last*radii[k+1]),c,d);
        }
        last=next;
    }
    for(int i=0;i<72;i++){
        double a=angle+2*pi*i/72;
        if(i==54)continue;
        auto seam=[&](double r,double t){return plane(rot({r,0},a+t));};
        quad(seam(86,0),seam(86,.046),seam(87.6,.046),seam(87.6,0),silver,iron);
    }
    auto hub=[&](double radius,C center,C edge){
        for(int j=0;j<64;j++){
            vertex(o,center);
            for(int k:{j,j+1})vertex(plane(rot({radius,0},k*pi/32)),edge);
        }
    };
    hub(26,shine,silver);hub(18,iron,night);hub(15,gold,{186,129,20});hub(13,iron,night);
    for(int i=0;i<6;i++){
        P screw=plane(rot({21,0},angle+i*pi/3+pi/6));
        disk(screw,2.3,iron,night,10);disk(screw,1.05,silver,iron,6);
    }
    for(int j=-1;j<=1;j++){
        auto p=[&](double x,double y){return plane(rot({x,y+4*j},angle));};
        quad(p(-6,-1),p(8,-1),p(6,1),p(-8,1),gold,gold);
    }
    // Fixed lock reference distinguishes centre from one complete turn.
    // Give the narrow reference marks contrast without filling the HUD.
    quad({84,25},{290,25},{290,39},{84,39},night,night);
    quad({88,30},{286,30},{286,34},{88,34},iron,iron);
    for(int i=-1;i<=1;i++){
        double x=187+i*79.2;
        quad({x-1,26},{x+1,26},{x+1,38},{x-1,38},silver,silver);
    }
    double x=187-99*std::max(-1.,std::min(1.,steer));
    quad({x-8,21},{x+8,21},{x+8,43},{x-8,43},night,night);
    quad({x-5,24},{x+5,24},{x+5,40},{x-5,40},gold,gold);
    // The triangle stays visible even when driver input matches wheel position.
    const double u=187-99*std::max(-1.,std::min(1.,input));
    constexpr C aqua{39,239,243};
    vertex({u,38},night);vertex({u-14,59},night);vertex({u+14,59},night);
    vertex({u,43},aqua);vertex({u-10,56},aqua);vertex({u+10,56},aqua);
}
inline void draw(double steer,double input,double clutch,double brake,double gas,double hand){
    glBegin(GL_TRIANGLES);
    pedal(0,clutch,{59,168,255});pedal(1,brake,{255,80,64});pedal(2,gas,{38,216,146});
    wheel(steer,input);handbrake(hand);
    glEnd();
}
}
