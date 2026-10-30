"""Plot durable all22 metrics. Run beside steady-all22.csv; output drift-comparison.png."""
from pathlib import Path
import pandas as pd
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
d=pd.read_csv(Path(__file__).with_name('steady-all22.csv'))
d['version']=d.file.str.extract(r'v(\d+)').astype(int)
fig,axes=plt.subplots(2,3,figsize=(14,8),layout='constrained')
for col,angle in enumerate([10,25,35]):
 a=axes[0,col]
 for v in range(10,16):
  q=d[(d.version==v)&(d.angle_min==angle)]
  std=q[q.tolerance=='standard'].set_index('file')
  loose=q[q.tolerance=='loose'].set_index('file')
  for j,(name,r) in enumerate(std.iterrows()):
   x=v+(j-(len(std)-1)/2)*.07
   a.plot([x,x],[r.longest_s,loose.loc[name,'longest_s']],color='#9da7b1')
   a.scatter(x,r.longest_s,color='#126c91',s=30)
   a.scatter(x,loose.loc[name,'longest_s'],facecolors='none',edgecolors='#126c91',s=35)
 a.axhline(1,color='#b66031',linestyle=':',linewidth=1)
 a.set(title=f'{angle}–45° body/travel angle',ylabel='Longest stable interval (seconds)',xticks=list(range(10,16)),xticklabels=[f'v{x}' for x in range(10,16)],ylim=(-.1,4))
 a.grid(axis='y',alpha=.2)
 b=axes[1,col]
 q=d[(d.angle_min==angle)&(d.tolerance=='standard')].groupby('version')[['positive_s','negative_s']].sum()
 b.bar(q.index,q.negative_s,label='Negative angle',color='#126c91')
 b.bar(q.index,q.positive_s,bottom=q.negative_s,label='Positive angle',color='#d7a351')
 b.set(ylabel='Eligible exposure (seconds)',xticks=list(range(10,16)),xticklabels=[f'v{x}' for x in range(10,16)])
 if col==0:b.legend(frameon=False)
fig.suptitle('Drift School • 22 recordings • descriptive comparison\nDots: individual runs, filled standard / hollow loose tolerances',fontsize=16)
fig.supxlabel('Stable = speed, radius and body angle held together. Unequal exposure/settings and driver adaptation prevent causal build claims.\nNested angle bands; zero means no qualifying interval ≥0.30s. Source: steady.py / steady-all22.csv.',fontsize=10)
fig.savefig(Path(__file__).with_name('drift-comparison.png'),dpi=160)
