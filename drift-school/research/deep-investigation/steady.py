"""Uniform 20Hz sustained-slide audit. Usage: steady.py input_directory output.csv.
Smoothed .25s headings/speed, no path/radius interpolation across angle wraps.
Thresholds are diagnostic conventions, not validated real-drift grading.
"""
import sys,glob,numpy as np,pandas as pd
from numpy.lib.stride_tricks import sliding_window_view as sw
rows=[]
for p in sorted(glob.glob(sys.argv[1]+'/drift-v*.csv.gz')):
 d=pd.read_csv(p,comment='#');t=(d.sim_s-d.sim_s.iloc[0]).to_numpy();T=np.arange(0,t[-1],.05)
 f=lambda c:np.interp(T,t,d[c]);sm=lambda a:pd.Series(a).rolling(5,center=True,min_periods=1).mean().to_numpy()
 b=np.rad2deg(sm(np.interp(T,t,np.unwrap(d.drift_rad))));b=(b+180)%360-180
 V=sm(np.hypot(f('vx_body_m_s'),f('vy_body_m_s')));heading=sm(np.interp(T,t,np.unwrap(d.travel_heading_rad)));o=sm(np.gradient(heading,T));R=V/np.maximum(abs(o),1e-6)
 for minimum in [10,25,35]:
  valid=(abs(b)>=minimum)&(abs(b)<=45)&(V*3.6>=25)&(abs(o)>np.deg2rad(5))&(R<250)&(f('handbrake')==0)&(f('brake')<.01)
  for limits in [(10,.15,.25),(15,.20,.40)]:
   best=0;start=None
   for dur in np.arange(.3,6.01,.05):
    n=round(dur/.05)+1;bb=sw(b,n);vv=sw(V,n);rr=sw(R,n);oo=sw(o,n)
    q=sw(valid,n).all(1)&(np.ptp(bb,axis=1)<=limits[0])&(np.ptp(vv,axis=1)<=limits[1]*np.mean(vv,axis=1))&(np.ptp(rr,axis=1)<=limits[2]*np.median(rr,axis=1))&(np.min(oo,axis=1)*np.max(oo,axis=1)>0)
    ids=np.flatnonzero(q)
    if len(ids):best=round(dur,2);start=round(T[ids[0]],2)
    elif dur>=3:break
   rows.append(dict(file=p.split('/')[-1],angle_min=minimum,tolerance='standard' if limits[0]==10 else 'loose',eligible_s=round(valid.sum()*.05,2),positive_s=round(sum(valid&(b>0))*.05,2),negative_s=round(sum(valid&(b<0))*.05,2),longest_s=best,start_s=start))
 print(p.split('/')[-1],flush=True)
pd.DataFrame(rows).to_csv(sys.argv[2],index=False)
