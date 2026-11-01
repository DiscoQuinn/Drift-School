"""Usage: python analyze.py INPUT.csv.gz [--output derived.pkl]. Requires pandas/numpy/scipy."""
import argparse,gzip,io,json,hashlib
import pandas as pd,numpy as np
from scipy.signal import savgol_filter
p=argparse.ArgumentParser();p.add_argument('input');p.add_argument('--output');a=p.parse_args();raw=gzip.open(a.input,'rt').read();d=pd.read_csv(io.StringIO(raw),comment='#');d['t']=d.sim_s;d['speed']=np.hypot(d.vx_body_m_s,d.vy_body_m_s)*3.6;d['beta']=np.rad2deg(d.drift_rad);d['yaw']=np.rad2deg(d.yaw_rate_rad_s)
for axle,ws in [('front',['FR','FL']),('rear',['RR','RL'])]:
 for axis in ['y','z']:d[axle+'F'+axis]=sum(d[w+'_F'+axis+'_N'] for w in ws)
d['rear_sx']=-(d.RR_force_sx_braking_positive+d.RL_force_sx_braking_positive)/2
rate=savgol_filter(np.unwrap(d.travel_heading_rad),21,3,deriv=1,delta=.01);d['path_radius']=np.where(abs(rate)>np.deg2rad(5),d.speed/3.6/abs(rate),np.nan)
def segments(m):
 f=np.r_[False,np.asarray(m),False];return np.flatnonzero(f[1:]!=f[:-1]).reshape(-1,2)
r={'sha256':hashlib.sha256(open(a.input,'rb').read()).hexdigest(),'samples':len(d),'start':d.t.iloc[0],'end':d.t.iloc[-1],'screens':[]}
for lower in [5,8,12]:
 m=d.beta.abs().between(lower,45)&d.speed.ge(30)&d.yaw.abs().ge(5);ss=segments(m);length=[(e-s)*.01 for s,e in ss];r['screens'].append(dict(lower=lower,samples=int(m.sum()),seconds=float(m.sum()*.01),segments=len(ss),over1=sum(x>=1 for x in length),over2=sum(x>=2 for x in length),max=max(length,default=0)))
valid=d.beta.abs().between(8,45)&d.speed.ge(30)&d.yaw.abs().ge(5);b=d.beta.rolling(201);v=d.speed.rolling(201);z=d.path_radius.rolling(201)
m=(valid.rolling(201).sum()==201)&(b.max()-b.min()<=10)&((v.max()-v.min())/v.mean()<=.1)&((z.max()-z.min())/z.mean()<=.2)&(z.count()==201)
r['joint_2s_overlapping_endpoints']=int(m.sum());r['joint_endpoint_intervals']=[[float(d.t.iloc[s]),float(d.t.iloc[e-1])] for s,e in segments(m)];r['speed_strata']={str((lo,hi)):int((valid&d.speed.ge(lo)&d.speed.lt(hi)).sum()) for lo,hi in [(30,60),(60,80),(80,100),(100,150)]};r['negative_beta_samples']=int((valid&(d.beta<0)).sum());r['positive_beta_samples']=int((valid&(d.beta>0)).sum())
print(json.dumps(r,indent=2,default=lambda n:n.item()))
if a.output:d.to_pickle(a.output)
