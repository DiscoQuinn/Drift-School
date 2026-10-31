"""Wheel-frame snapshot extraction; forward rolling only, not patch deformation.
Usage: python wheel_frame.py recording.csv.gz 2320.3 2320.45 ...
Angles include exported toe/steering. Cross-phase logging prevents exact dynamics balance.
"""
import sys,json
import numpy as np
import pandas as pd
d=pd.read_csv(sys.argv[1],comment='#')
out=[]
for t in map(float,sys.argv[2:]):
 r=d.iloc[np.argmin(np.abs(d.sim_s-t))]
 item={'sim_s':float(r.sim_s),'wheels':{}}
 for w in ['FR','FL','RR','RL']:
  a=r[w+'_angle_rad'];c=np.cos(a);s=np.sin(a)
  vx=r[w+'_vx_m_s'];vy=r[w+'_vy_m_s']
  along=vx*c+vy*s;cross=-vx*s+vy*c
  fx=r[w+'_Fx_N']*c+r[w+'_Fy_N']*s
  fy=-r[w+'_Fx_N']*s+r[w+'_Fy_N']*c
  fz=r[w+'_Fz_N'];valid=bool(r[w+'_contact'] and along>1 and fz>20)
  item['wheels'][w]={'valid_forward':valid,'along':along,'cross':cross,'alpha_deg':float(np.degrees(np.arctan2(cross,along))) if valid else None,'kappa_drive_positive':float((r[w+'_tread_m_s']-along)/abs(along)) if valid else None,'Fx_wheel_N':float(fx),'Fy_wheel_N':float(fy),'Fz_N':float(fz),'Fy_over_Fz':float(fy/fz) if fz>20 else None}
 out.append(item)
print(json.dumps(out,indent=2))
