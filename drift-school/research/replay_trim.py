"""Fixed-recorded-contact comparison; NOT a new vehicle simulation/playtest.
Usage: python replay_trim.py /path/to/replay_trim input.csv.gz ...
Requires pandas/numpy; executable compiled from replay_trim.cpp.
"""
import sys,subprocess,io
import numpy as np,pandas as pd
for path in sys.argv[2:]:
 d=pd.read_csv(path,comment='#');rad=np.pi/180;rows=[]
 for j,a in d.iterrows():
  row=[.01,a.vx_body_m_s,a.drift_rad,a.helper5,a.helper3*rad]
  for w in ['FR','FL']:
   row += [a[w+'_vx_m_s'],a[w+'_vy_m_s'],a[w+'_Fz_N'],a[w+'_angle_rad'],int(a[w+'_contact'])]
  rows.append(' '.join(map(str,row)))
 result=subprocess.run([sys.argv[1]],input='\n'.join(rows),text=True,capture_output=True,check=True)
 p=np.loadtxt(io.StringIO(result.stdout));q=(abs(d.drift_rad).between(25*rad,45*rad))&(abs(d.helper5).between(.15,.4))&(p[:,3]>.99)&(d.vx_body_m_s>7)
 before=abs(d.helper2-d.helper0);after=abs(p[:,1]-p[:,0])/rad
 print(path,'eligible seconds',q.sum()*.01,'median requested target/road gap deg: old',np.median(before[q]),'new',np.median(after[q]))
