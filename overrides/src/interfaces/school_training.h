#pragma once
#include <algorithm>
#include <cmath>

namespace schoolTraining {
constexpr double cornerRadius[] = {12.6, 28, 50.4};
constexpr double cornerHalfWidth[] = {4.95, 4.5, 4.5};
constexpr double cornerRunup[] = {18.5, 37, 69.375};
constexpr double firstCone = 695, spacing = 25.3;
constexpr double lastCone = firstCone+8*spacing;
constexpr double entryGate = firstCone-20, exitGate = lastCone+20;
constexpr double mirrorX = entryGate+exitGate;
constexpr double firstSwitch = firstCone+spacing/2;
struct ConeContact { double nx, ny, armX, armY, depth; };

inline ConeContact manjiContact(double x, double y, double yaw, double halfLength, double halfWidth)
{
    if (std::abs(y-310) > 4 || x < firstCone-4 || x > lastCone+4) return {};
    const int i = std::max(0,std::min(8,int(std::lround((x-firstCone)/spacing))));
    const double dx = firstCone+spacing*i-x, dy = 310-y;
    const double cs = std::cos(yaw), sn = std::sin(yaw);
    const double lx = dx*cs+dy*sn, ly = -dx*sn+dy*cs;
    double ax = std::max(-halfLength,std::min(halfLength,lx));
    double ay = std::max(-halfWidth,std::min(halfWidth,ly));
    double nx = ax-lx, ny = ay-ly;
    const double distance = std::sqrt(nx*nx+ny*ny);
    if (distance >= .27) return {};
    if (distance > .00001) return {nx/distance,ny/distance,ax,ay,.27-distance};
    const double frontGap = halfLength-std::abs(lx);
    const double sideGap = halfWidth-std::abs(ly);
    if (frontGap < sideGap) {
        const double sign = lx >= 0 ? 1 : -1;
        return {-sign,0,sign*halfLength,ay,.27+frontGap};
    }
    const double sign = ly >= 0 ? 1 : -1;
    return {0,-sign,ax,sign*halfWidth,.27+sideGap};
}
}
