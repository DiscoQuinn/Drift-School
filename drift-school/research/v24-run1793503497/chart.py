import pandas as pd,matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
D=pd.read_pickle('v24-derived.pkl');plt.rcParams.update({'font.size':11,'axes.spines.top':False,'axes.spines.right':False})
fig,ax=plt.subplots(3,2,figsize=(14,10),layout='constrained',sharex='col')
x=D[D.t.between(74.506,76.506)];t=x.t
ax[0,0].plot(t,-x.beta,color='#007e85');ax[0,0].set(title='A: a genuinely steadier two-second slide',ylabel='Slide angle magnitude (deg)',ylim=(0,45))
ax[1,0].plot(t,x.speed,color='#6643a6');ax[1,0].set(ylabel='Speed (km/h)',ylim=(70,100))
ax[2,0].plot(t,x.path_radius,color='#b65715');ax[2,0].set(ylabel='Estimated path radius (m)',ylim=(30,60),xlabel='Simulation time (s)')
x=D[D.t.between(142.306,143.006)];t=x.t
ax[0,1].plot(t,x.yaw,color='#6643a6',label='Yaw rate');ax[0,1].axhline(0,color='gray',lw=1);ax[0,1].set(title='B: a remaining snap under full throttle',ylabel='Body rotation (deg/s)');ax[0,1].legend()
for col,color,label in [('driver_request_deg','#c38400','Requested driver offset'),('driver_offset_deg','#007e85','Applied driver offset'),('helper3','#242b3b','Steering command')]:ax[1,1].plot(t,x[col],color=color,label=label)
ax[1,1].set(ylabel='Steering / offset (deg)');ax[1,1].legend(fontsize=9)
for col,color,label in [('frontFy','#1677aa','Front sideways force'),('rearFy','#b6284e','Rear sideways force')]:ax[2,1].plot(t,x[col]/1000,color=color,label=label)
ax[2,1].axhline(0,color='gray',lw=1);ax[2,1].set(ylabel='Body-frame side force (kN)',xlabel='Simulation time (s)');ax[2,1].legend(fontsize=9)
for a in ax.flat:a.grid(alpha=.2)
fig.suptitle('V24: longer slides and a steadier window — snap-back is still present',fontsize=17,weight='bold')
fig.text(.01,-.045,'NEW CONTINUOUS throughout. One run: 135.68 s / 13,568 samples, 100 Hz, no reported drops. Fixed 80°C grip, LSD, wear 0.\nPath radius = speed / travel-heading turn rate; heading smoothed with a 21-sample cubic Savitzky–Golay derivative; not cyan ICR.\nForce/body/driver diagnostics have different sample phases. Compared runs have different speeds and driver adaptation; no causal build claim.',fontsize=10)
fig.savefig('v24-review/V24-first-run-review.png',dpi=155,bbox_inches='tight')
