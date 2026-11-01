import pandas as pd,matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
D=pd.read_pickle('v24-second-derived.pkl');x=D[D.t.between(508.438,517)];plt.rcParams.update({'font.size':11,'axes.spines.top':False,'axes.spines.right':False})
fig,ax=plt.subplots(3,1,figsize=(12,9),sharex=True,layout='constrained')
ax[0].plot(x.t,-x.beta,color='#00848a',lw=2,label='Slide angle magnitude');ax[0].axhline(45,color='gray',ls='--',lw=1,label='45° boundary');ax[0].set(ylabel='Body/travel angle (deg)',ylim=(0,50));ax[0].legend(loc='upper left')
ax[1].plot(x.t,x.speed,color='#6543a2',lw=2);ax[1].set(ylabel='Speed (km/h)',ylim=(90,125))
ax[2].plot(x.t,x.yaw,color='#b52954',lw=2,label='Yaw rate');ax[2].axhline(0,color='gray',lw=1);ax[2].set(ylabel='Body rotation (deg/s)',xlabel='Recorded simulation time (s)');ax[2].legend(loc='upper left')
for a in ax:
 a.axvspan(515.608,516.608,color='#d3ece5',alpha=.8);a.grid(alpha=.2)
ax[0].annotate('Gentler unwind: ≈42° → 6°',xy=(516.5,7),xytext=(512.8,7),arrowprops={'arrowstyle':'->'},fontsize=12)
fig.suptitle('V24 second run: a longer slide, then a gentler unwind',fontsize=17,weight='bold')
fig.text(.01,-.045,'NEW CONTINUOUS throughout; LOCKED rear differential (equal logged rear wheel speeds), fixed 80°C grip, zero wear.\nThe 8–45° screening segment lasts 7.13 s; its entire duration is not constant-speed/radius/angle equilibrium.\nOne 75.72 s recording, 7,572 samples at 100 Hz, no drops. Green shading marks unwind, not an inferred driver intention.',fontsize=10)
fig.savefig('v24-second-review/V24-second-run-unwind.png',dpi=155,bbox_inches='tight')
