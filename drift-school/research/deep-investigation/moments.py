"""Approximate planar moment reconstruction; lever arms inferred from contact velocities.
Not an exact full-chassis balance: roll/pitch, gyros, aero and phase offsets omitted.
Usage: python moments.py logfile.csv.gz > output.json
"""
import sys,json,numpy as np,pandas as pd
d=pd.read_csv(sys.argv[1],comment='#');t=d.sim_s-d.sim_s.iloc[0];r=d.yaw_rate_rad_s
valid=abs(r)>.5;arms={};M=0
for w in ['FR','FL','RR','RL']:
 x=(d[w+'_vy_m_s']-d.vy_body_m_s)/r;y=(d.vx_body_m_s-d[w+'_vx_m_s'])/r
 arms[w]=[float(x[valid].median()),float(y[valid].median())]
 d[w+'_M']=arms[w][0]*d[w+'_Fy_N']-arms[w][1]*d[w+'_Fx_N'];M+=d[w+'_M']
rows=[]
for tt in ([float(x) for x in sys.argv[2:]] or [17.4,17.6,17.8,18.,18.2]):
 i=abs(t-tt).argmin();a=d.iloc[i]
 rows.append(dict(t=float(t.iloc[i]),speed_kmh=float(np.hypot(a.vx_body_m_s,a.vy_body_m_s)*3.6),beta_deg=float(np.rad2deg(a.drift_rad)),yaw_deg_s=float(np.rad2deg(a.yaw_rate_rad_s)),front_M=float(a.FR_M+a.FL_M),rear_M=float(a.RR_M+a.RL_M),sum_tire_M=float(M.iloc[i]),logged_I_alpha=float(a.yaw_inertia_kgm2*a.yaw_accel_rad_s2),throttle=float(a.throttle),rear_tread_minus_road=[float(a[w+'_tread_m_s']-a[w+'_road_along_m_s']) for w in ['RR','RL']]))
print(json.dumps(dict(lever_arms_m=arms,events=rows),indent=2))

