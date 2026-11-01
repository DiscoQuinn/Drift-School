import pandas as pd,matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
plt.rcParams.update({'font.size':11,'axes.spines.top':False,'axes.spines.right':False})
fig,ax=plt.subplots(3,2,figsize=(13,9),sharex='col',layout='constrained')
for j,(stem,lo,hi,title) in enumerate([('1793505896-4',53.14,60.82,'Run 4: gain 0.9 / response 60 ms'),('1793506279-7',352.412,357.492,'Run 7: gain 0.9 / response 20 ms')]):
 D=pd.read_pickle('v24-gain-review/'+stem+'.pkl');x=D[D.t.between(lo,hi)];t=x.t-lo
 for i,(col,color,yl,limits) in enumerate([('beta','#00848a','Slide angle magnitude (deg)',(0,45)),('speed','#6742a4','Speed (km/h)',(80,120)),('path_radius','#b45714','Estimated path radius (m)',(40,90))]):
  ax[i,j].plot(t,-x[col] if col=='beta' else x[col],color=color,lw=2);ax[i,j].set(ylabel=yl,ylim=limits);ax[i,j].grid(alpha=.2)
 ax[0,j].set_title(title);ax[2,j].set_xlabel('Seconds from selected slide entry')
fig.suptitle('Reduced road following: two useful results to preserve',fontsize=17,weight='bold')
fig.text(.01,-.045,'Both: NEW CONTINUOUS, LOCKED differential, temperature BYPASS. These are selected examples, not matched attempts.\nLeft: 7.69 s inside 8–45°. Right: 5.09 s, at a deeper angle and lower speed. Different response, speed and driver adaptation prevent a causal ranking.\nPath radius uses travel-heading derivative (21-sample cubic Savitzky–Golay); not cyan ICR. Full joint stability is assessed separately in 2 s windows.',fontsize=10)
fig.savefig('v24-gain-review/V24-gain-comparison.png',dpi=155,bbox_inches='tight')
