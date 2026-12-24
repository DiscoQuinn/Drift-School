#pragma once
#include <school_driver_inputs.h>
#include <car.h>
#include <sstream>
#include <iomanip>
#include <locale>
#include <cmath>
#include <string>
#include <school_orbit.h>
// Column order is a file format. Match schoolLogPublicRow first, then
// schoolCapturePhysics and the shared schoolInputs suffix. Update TELEMETRY.md
// and check the reader before changing the schema or the order of wheels.
static std::string schoolLogColumns(){
    std::string h="sim_s,dt_s,x_m,y_m,body_heading_rad,travel_heading_rad,travel_valid,drift_rad,radius_m,radius_error_m,orbit_bearing_rad,orbit_rate_rad_s,vx_body_m_s,vy_body_m_s,yaw_rate_rad_s,yaw_accel_rad_s2,ax_body_m_s2,ay_body_m_s2,throttle,brake,handbrake,steer_cmd,gear,engine_rad_s,mask";
    for(int i=0;i<7;++i)h+=",setting"+std::to_string(i);
    for(int i=0;i<6;++i)h+=",helper"+std::to_string(i);
    const char* n[]={"FR","FL","RR","RL"};
    for(int i=0;i<4;++i)for(const char* f:{"angle_rad","vx_m_s","vy_m_s","contact","tread_m_s","road_along_m_s","slip_norm","slip_side","slip_accel","Fx_N","Fy_N","Fz_N","temp_K","aligning_Nm"})h+=","+std::string(n[i])+"_"+f;
    h+=",air_C,clutch_transfer,yaw_inertia_kgm2,physics_temp_enabled,rear_diff_input_Nm,engine_torque_Nm";
    for(int i=0;i<4;++i)for(const char* f:{"width_m","radius_m","wheel_I_kgm2","effective_spin_I_kgm2","brake_torque_Nm","axis_net_torque_Nm","tire_spin_torque_Nm","grip_factor","wear","graining","surface_mu"})h+=","+std::string(n[i])+"_"+f;
    h+=",temp_grip_mode,fixed_grip_temp_C,throttle_raw_axis,throttle_calibrated,throttle_mapped,throttle_sensitivity,throttle_gain,throttle_axis_valid";
    for(int i=0;i<4;++i)h+=","+std::string(n[i])+"_grip_temp_K,"+std::string(n[i])+"_thermal_grip_factor";
    h+=",slide_control_blend,player_trim_deg";
    h+=",rear_diff_type,rear_diff_lock_input_Nm,rear_diff_max_bias,trans_reflected_I_kgm2,fuel_kg,physics_features";
    for(int i=0;i<4;++i)for(const char* f:{"probe_valid","force_dt_s","force_alpha_rad","force_sx_braking_positive","force_sy","force_Fz_N","raw_Ft_N","raw_Fn_N","used_Ft_N","used_Fn_N","force_spin_rad_s","post_spin_rad_s","force_vx_body_m_s","force_vy_body_m_s","static_x_m","static_y_m"})h+=","+std::string(n[i])+"_"+f;
    h+=",steering_mode,driver_request_deg,driver_offset_deg,road_baseline_deg,steer_unclipped_target_deg,steer_lock_clip_deg,driver_rate_limited,steering_road_valid";
    h+=schoolInputs::columns();
    return h;
}

static std::string schoolLogPublicRow(const tCarElt* c,double t,double dt,const double* ref){
    auto o=schoolOrbit(c->_pos_X,c->_pos_Y,c->_yaw,c->_speed_x,c->_speed_y,ref[0],ref[1]);
    std::ostringstream out;out.imbue(std::locale::classic());out<<std::fixed<<std::setprecision(4);
    out<<t<<','<<dt<<','<<c->_pos_X<<','<<c->_pos_Y<<','<<c->_yaw<<','<<o.travel<<','<<(c->_speed_x*c->_speed_x+c->_speed_y*c->_speed_y>.01)<<','<<o.slip<<','<<o.radius<<','<<o.radius-ref[2]<<','<<o.bearing<<','<<o.orbitRate<<','<<c->_speed_x<<','<<c->_speed_y<<','<<c->_yaw_rate<<','<<c->_DynGC.acc.az<<','<<c->_accel_x<<','<<c->_accel_y<<','<<c->_accelCmd<<','<<c->_brakeCmd<<','<<c->_ebrakeCmd<<','<<c->_steerCmd<<','<<c->_gear<<','<<c->_enginerpm<<','<<GfSchoolAssistMask();
    for(int i=0;i<7;++i)out<<','<<GfSchoolSetting(i);
    for(int i=0;i<6;++i)out<<','<<GfSchoolSteeringDiagnostic(i);
    for(int i=0;i<4;++i){const auto& w=c->priv.wheel[i];double a=w.relPos.az;
        out<<','<<a<<','<<w.contactVelocityX<<','<<w.contactVelocityY<<','<<w.contactValid<<','<<w.spinVel*c->_wheelRadius(i)<<','<<(w.contactVelocityX*std::cos(a)+w.contactVelocityY*std::sin(a))<<','<<w.slipNorm<<','<<w.slipSide<<','<<w.slipAccel<<','<<w.Fx<<','<<w.Fy<<','<<w.Fz<<','<<w.temp_mid<<','<<w.aligningMoment;
    }
    return out.str();
}
