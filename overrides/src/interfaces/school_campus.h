#pragma once
#include <cmath>
// Each exercise keeps its original coordinate system for judging and tests.
// Only convert world position and heading. Body-relative inputs stay unchanged.
namespace schoolCampus {
enum Area { Intro, Donut, Eight, Manji, Corner };
struct Pose { double x,y,h; };
inline Pose map(int area,double x,double y,double h,bool inverse){
    struct Origin { double x,y,u,v,degrees; };
    static const Origin site[]={{691.5,273,879,79,-90},{675,200,790,78,0},
        {835,200,696,184,79},{796.2,310,795,305,0},{790,88,883,184,-15}};
    const auto& a=site[area];
    double angle=a.degrees*.017453292519943295*(inverse?-1:1);
    double c=std::cos(angle),s=std::sin(angle);
    x-=inverse?a.u:a.x; y-=inverse?a.v:a.y;
    return {(inverse?a.x:a.u)+c*x-s*y,(inverse?a.y:a.v)+s*x+c*y,h+angle};
}
inline Pose local(int area,double x,double y,double h=0){return map(area,x,y,h,true);}
inline Pose world(int area,double x,double y,double h=0){return map(area,x,y,h,false);}
inline int circles(double x,double y){
    auto p=local(Eight,x,y);
    double u=std::abs(p.x-835)-50,v=p.y-200;
    return u*u+v*v < (x-790)*(x-790)+(y-78)*(y-78) ? Eight : Donut;
}
}
