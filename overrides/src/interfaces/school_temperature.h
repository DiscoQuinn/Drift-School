#pragma once
#include <cmath>
namespace school {
// Existing thermal curve, isolated for diagnostics. Temperatures in kelvin.
inline double thermalGrip(double t,double air,double optimum) {
    const double low=optimum-20;
    double di;
    if(t<low)di=(t-low)/(low-air)+(t-air)/(air-low)*.125;
    else if(t<=optimum)di=(t-optimum)/20*.125;
    else di=(t-optimum)/(optimum-air);
    return (1-std::fmin(di*di,1.0))*.25+.75;
}
inline double temperatureGripAdjustment(double cachedGrip,double currentThermal,
                                        double selectedThermal,bool wornOut) {
    return wornOut?cachedGrip:cachedGrip/currentThermal*selectedThermal;
}
}
