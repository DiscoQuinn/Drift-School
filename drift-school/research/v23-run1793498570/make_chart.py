import pathlib,sys
import pandas as pd,numpy as np,matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
D=pd.read_pickle('v23-data.pkl');plt.rcParams.update({'font.size':11,'axes.spines.top':False,'axes.spines.right':False})
fig,axs=plt.subplots(3,2,figsize=(14,10),sharex='col',layout='constrained')
for j,(lo,hi,title) in enumerate([(42.8,43.55,'A: reverses with throttle held fully on'),(188.6,189.35,'B: reverses after a throttle lift')]):
 x=D[D.t.between(lo,hi)];t=x.t
 a=axs[0,j];a.plot(t,x.yaw,color='#663ca5',lw=2,label='Yaw rate (deg/s)');a.axhline(0,color='gray',lw=1);a.set(title=title,ylabel='Body rotation (deg/s)');a.legend(loc='lower left');a.grid(alpha=.2)
 a=axs[1,j];a.plot(t,x.throttle*100,color='#e39400',lw=2,label='Final throttle (%)');a.plot(t,x.rear_sx*100,color='#008793',lw=2,label='Mean rear driving slip (%)');a.set(ylabel='Throttle / driving slip (%)');a.legend(loc='upper right');a.grid(alpha=.2)
 a=axs[2,j]
 for c,color,label in [('frontFy','#1677aa','Front sideways force'),('rearFy','#b6284e','Rear sideways force'),('frontFz','#1677aa','Front vertical load'),('rearFz','#b6284e','Rear vertical load')]:a.plot(t,x[c]/1000,color=color,lw=2 if 'Fy' in c else 1.3,ls='-' if 'Fy' in c else '--',label=label)
 a.set(ylabel='Force / load (kN)',xlabel='Recorded simulation time (seconds)');a.grid(alpha=.2);a.legend(fontsize=9,loc='lower left')
fig.suptitle('V23: two routes out of a drift — the same cure is not established',fontsize=17,weight='bold')
fig.text(.01,-.045,'Yaw rate: how fast the body rotates. Driving slip: wheel circumference speed above along-wheel road speed (mean of rear native ratios).\nSolid forces are body-frame lateral sums; dashed loads are vertical sums. Tire-force and body-state sample phases differ.\nOne run, 19.428–217.618 s, 19,820 samples at 100 Hz. LSD mode; fixed 80°C grip; zero recorded wear. No full moment/energy closure.',fontsize=10)
fig.savefig('v23-review/V23-drift-loss-comparison.png',dpi=160,bbox_inches='tight')
