import numpy as np
import matplotlib.pyplot as plt
k=np.linspace(0,1,1001);a=np.linspace(0,45,1001)
def mf(x,B,C,E):return np.sin(C*np.arctan(B*x-E*(B*x-np.arctan(B*x))))
def game(x):return mf(x,9,5/3,.7)
# Published Table2, nominal load dfz=0, camber0, lambda=1.
# Retain published shifts; take magnitude for lateral sign convention.
x=k-.00227143
long=1.10206790*mf(x,38.50310903/(1.39708965*1.10206790),1.39708965,-.45925516*(1+.90674124*np.sign(x)))+.05759227
x=np.deg2rad(a)+.001696
K=-17.36182*np.sin(2*np.arctan(1/2.293896))
lat=abs(.932775*mf(x,K/(1.276760*.932775),1.276760,-1.399340*(1-.178860*np.sign(x)))+.006931)
fig,axs=plt.subplots(1,2,figsize=(12,5))
for ax,x,g,y,title,xlabel in [(axs[0],100*k,game(k),long,'Pure longitudinal shape','Braking slip (%)'),(axs[1],a,game(np.sin(np.deg2rad(a))),lat,'Pure lateral shape','Tire slip angle (degrees)')]:
 ax.plot(x,g/g.max(),label='Game common-scale equation',lw=2.5);ax.plot(x,y/y.max(),label='Hankook 205/65R15 published fit',lw=2.5);ax.set(title=title,xlabel=xlabel,ylabel='Force / own plotted peak',ylim=(0,1.1));ax.grid(alpha=.25);ax.legend(fontsize=9)
fig.suptitle('Game vs real-tire fitted parameters — SHAPE COMPARISON',fontsize=15)
fig.text(.5,.015,'Real tire: Sensors 2018, 18, 896, Table 2 / Eqs 1–20 • nominal load, zero camber, road scale 1\nPublished experimental fit, NOT raw measured points • test-condition match and combined-slip validation remain incomplete',ha='center',fontsize=9)
fig.tight_layout(rect=[0,.09,1,.94]);fig.savefig('curve-research/tire-overlay.png',dpi=170)
