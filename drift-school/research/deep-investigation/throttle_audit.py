import glob,pandas as pd,numpy as np,json
rows=[]
for p in sorted(glob.glob('/workspace/scratch/47021e8e15ed/upload/drift-v*.gz')):
 d=pd.read_csv(p,comment='#')
 if 'throttle_mapped' not in d:continue
 dt=np.median(np.diff(d.sim_s));q=d.throttle_mapped-d.throttle>1e-4;c=q&(abs(d.throttle-.1)<1e-5);sl=abs(np.rad2deg(d.drift_rad)).between(10,45)&(np.hypot(d.vx_body_m_s,d.vy_body_m_s)>7)
 rows.append(dict(file=p.split('/')[-1],seconds=float(d.sim_s.iloc[-1]-d.sim_s.iloc[0]),intervened_seconds=float(q.sum()*dt),clamped_point1_seconds=float(c.sum()*dt),clamp_clutch_zero_seconds=float((c&(d.clutch_transfer==0)).sum()*dt),clamp_during_slide_seconds=float((c&sl).sum()*dt),sensitivity_min=float(d.throttle_sensitivity.min()),sensitivity_max=float(d.throttle_sensitivity.max()),mapped_calibrated_max_difference=float(abs(d.throttle_mapped-d.throttle_calibrated).max())))
print(json.dumps(rows,indent=2))
