import gzip,io,json,hashlib,pathlib,argparse
import pandas as pd,numpy as np
parser=argparse.ArgumentParser();parser.add_argument('input',type=pathlib.Path);args=parser.parse_args();p=args.input;raw=gzip.decompress(p.read_bytes()).decode();d=pd.read_csv(io.StringIO(raw),comment='#');d['t']=d.sim_s;d['speed']=np.hypot(d.vx_body_m_s,d.vy_body_m_s)*3.6;d['beta']=np.rad2deg(d.drift_rad);d['yaw']=np.rad2deg(d.yaw_rate_rad_s)
d['rear_sx']=-(d.RR_force_sx_braking_positive+d.RL_force_sx_braking_positive)/2
d['rearFy']=d.RR_Fy_N+d.RL_Fy_N;d['frontFy']=d.FR_Fy_N+d.FL_Fy_N;d['rearFz']=d.RR_Fz_N+d.RL_Fz_N;d['frontFz']=d.FR_Fz_N+d.FL_Fz_N
print('time',d.t.iloc[[0,-1]].tolist(),'dt',np.diff(d.t).min(),np.diff(d.t).max(),'hash',hashlib.sha256(p.read_bytes()).hexdigest())
for c in ['mask','setting0','setting1','setting2','temp_grip_mode','fixed_grip_temp_C','rear_diff_type','rear_diff_lock_input_Nm','rear_diff_max_bias','yaw_inertia_kgm2','physics_features','throttle_axis_valid','FR_width_m','RR_width_m','RR_grip_factor','RR_wear','RR_surface_mu']:
 print(c,d[c].min(),d[c].max(),d[c].value_counts().head(5).to_dict())
print('throttle',d[['throttle','throttle_calibrated','throttle_mapped']].describe().to_string())
print('speeds',d.speed.describe().to_dict())
def segments(mask):
 a=mask.to_numpy() if hasattr(mask,'to_numpy') else mask
 idx=np.flatnonzero(np.r_[False,a,False][1:]!=np.r_[False,a,False][:-1]);return [(int(s),int(e-1)) for s,e in idx.reshape(-1,2)]
events=[]
for lo in [5,8,12]:
 for speed in [20,30,40]:
  mask=d.beta.abs().between(lo,45)&(d.speed>=speed)&(d.yaw.abs()>=5)
  seg=segments(mask);dur=[d.t.iloc[e]-d.t.iloc[s]+.01 for s,e in seg]
  print('exposure',lo,speed,'seconds',mask.sum()*.01,'segments',len(seg),'over1',sum(x>=1 for x in dur),'over2',sum(x>=2 for x in dur),'max',max(dur,default=0))
  if lo==8 and speed==30:
   for s,e in seg:
    if d.t.iloc[e]-d.t.iloc[s]>=.5:events.append(dict(start=s,end=e,t0=d.t.iloc[s],t1=d.t.iloc[e],duration=d.t.iloc[e]-d.t.iloc[s]+.01,betamin=d.beta.iloc[s:e+1].min(),betamax=d.beta.iloc[s:e+1].max(),speed0=d.speed.iloc[s],speed1=d.speed.iloc[e],yaw0=d.yaw.iloc[s],yaw1=d.yaw.iloc[e]))
events.sort(key=lambda x:-x['duration']);print('longest',json.dumps(events[:20],indent=2));pathlib.Path('v23-events.json').write_text(json.dumps(events,indent=2))
d.to_pickle('v23-data.pkl')
