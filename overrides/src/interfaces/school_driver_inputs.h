#pragma once
#include <ostream>
namespace schoolInputs {
inline const char* columns() {
    return ",throttle_input,brake_input,steer_input,clutch_input,clutch_cmd,clutch_down,handbrake_down,clutch_presses,clutch_releases,handbrake_presses,handbrake_releases";
}
template<class Car> inline void append(std::ostream& out,const Car& car) {
    const auto& p=car.priv;
    out<<','<<p.schoolThrottleMapped<<','<<p.schoolBrakeInput<<','<<p.schoolSteerInput
       <<','<<p.schoolClutchInput<<','<<car._clutchCmd<<','<<int(p.schoolClutchInput>.5)
       <<','<<p.schoolHandbrakeDown<<','<<p.schoolClutchPresses<<','<<p.schoolClutchReleases
       <<','<<p.schoolHandbrakePresses<<','<<p.schoolHandbrakeReleases;
}
}
