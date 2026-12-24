#pragma once
#include <cmath>

namespace schoolEye {
struct Vec {
    double x,y,z;
    Vec operator-(Vec a)const {return {x-a.x,y-a.y,z-a.z};}
    Vec cross(Vec a)const {return {y*a.z-z*a.y,z*a.x-x*a.z,x*a.y-y*a.x};}
    double dot(Vec a)const {return x*a.x+y*a.y+z*a.z;}
    Vec unit()const {
        const double n=std::sqrt(dot(*this));
        return n>1e-8?Vec{x/n,y/n,z/n}:Vec{};
    }
};
// Coordinates are normalized to the camera viewport, bottom left origin.
template<class Marker>
void project(Marker& p,Vec eye,Vec center,Vec up,double fovy,double aspect) {
    p.visible=false;
    const Vec forward=(center-eye).unit(), right=forward.cross(up).unit();
    const Vec delta=Vec{p.x,p.y,p.z}-eye;
    const double depth=delta.dot(forward);
    if(depth<.2 || aspect<=0 || fovy<=0 || fovy>=179) return;
    const double height=2*depth*std::tan(fovy*3.141592653589793/360.);
    p.u=.5+delta.dot(right)/(aspect*height);
    p.v=.5+delta.dot(right.cross(forward))/height;
    p.visible=p.u>.035 && p.u<.965 && p.v>.05 && p.v<.95;
}
}
