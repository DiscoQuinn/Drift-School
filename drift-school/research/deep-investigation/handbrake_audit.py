import glob,pandas as pd,numpy as np,json
out=[]
for p in sorted(glob.glob('/workspace/scratch/47021e8e15ed/upload/drift-v*.gz')):
 d=pd.read_csv(p,comment='#')
 if 'FR_brake_torque_Nm' not in d:continue
 q=(d.handbrake>0)&(d.brake<.001)
 if not q.any():continue
 out.append(dict(file=p.split('/')[-1],samples=int(q.sum()),front_brake_max_Nm=float(d.loc[q,['FR_brake_torque_Nm','FL_brake_torque_Nm']].max().max()),rear_brake_max_Nm=float(d.loc[q,['RR_brake_torque_Nm','RL_brake_torque_Nm']].max().max()),rear_max_abs_tread=float(d.loc[q,['RR_tread_m_s','RL_tread_m_s']].abs().max().max())))
print(json.dumps(out,indent=2))
