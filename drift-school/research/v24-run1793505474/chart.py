import pandas as pd,matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
D=pd.read_pickle('v24-third-derived.pkl');x=D[D.t.between(126.8,127.65)];plt.rcParams.update({'font.size':11,'axes.spines.top':False,'axes.spines.right':False})
fig,ax=plt.subplots(3,1,figsize=(11,9),sharex=True,layout='constrained')
ax[0].plot(x.t,x.yaw,color='#6840a4',lw=2);ax[0].axhline(0,color='gray',lw=1);ax[0].set(ylabel='Body rotation (deg/s)',title='Rotation reverses while throttle stays at 100%')
ax[1].plot(x.t,x.driver_request_deg,color='#d18c00',lw=2,label='Requested offset');ax[1].plot(x.t,x.driver_offset_deg,color='#00848a',ls='--',lw=2,label='Applied offset');ax[1].set(ylabel='Driver offset (degrees)');ax[1].legend()
for c,color,label in [('frontFy','#1677aa','Front sideways force'),('rearFy','#b52954','Rear sideways force'),('frontFz','#1677aa','Front vertical load')]:ax[2].plot(x.t,x[c]/1000,color=color,ls='--' if c.endswith('Fz') else '-',lw=2,label=label)
ax[2].axhline(0,color='gray',lw=1);ax[2].set(ylabel='Force / load (kN)',xlabel='Recorded simulation time (s)');ax[2].legend()
for a in ax:a.grid(alpha=.2)
fig.suptitle('V24 temperature-bypass run: the catch remains without heat-related grip loss',fontsize=15,weight='bold')
fig.text(.01,-.05,'NEW CONTINUOUS, LOCKED diff, road gain 1.0, response 60 ms. Thermal grip BYPASS; all grip multipliers 1.0.\nFront-right temperature ≈75.3°C and nearly constant in this event; actual temperature is still simulated.\nNeutral input requests zero offset around a moving road reference. Force/driver/body sampling phases differ; not exact moment closure.',fontsize=10)
fig.savefig('v24-third-review/V24-temperature-bypass-review.png',dpi=155,bbox_inches='tight')
