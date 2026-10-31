import numpy as np
import matplotlib.pyplot as plt
C=5/3;B=15/C
def f(a,k):
 y=np.sin(np.deg2rad(a));s=np.hypot(y,k);m=np.sin(C*np.arctan(B*s*.3+.7*np.arctan(B*s)));return m*np.divide(k,s,out=np.zeros_like(s),where=s>1e-6),m*np.divide(y,s,out=np.zeros_like(s),where=s>1e-6)
fig,axs=plt.subplots(1,3,figsize=(15,4.8))
k=np.linspace(0,1.5,601);a=np.linspace(0,45,601)
axs[0].plot(k*100,f(0,k)[0]);axs[0].set(xlabel="Drive slip (%)",ylabel="Force / common force scale",title="Pure acceleration")
axs[1].plot(a,f(a,0)[1]);axs[1].set(xlabel="Tire slip angle (degrees)",title="Pure cornering")
for angle in [3,6,10,20,35]:axs[2].plot(k*100,f(angle,k)[1],label=f"{angle}°")
axs[2].set(xlabel="Drive slip (%)",title="Cornering force during wheelspin");axs[2].legend(title="Tire slip angle")
for ax in axs:ax.grid(alpha=.25);ax.set_ylim(0,1.05)
fig.suptitle("Drift School tire shape — Ca 15 / R 0.5 / E 0.7",fontsize=16)
fig.text(.5,.015,"Equation reconstruction only • excludes load/skill/camber/axis scaling and transient dynamics • no real-tire measurements overlaid",ha="center",fontsize=10)
fig.tight_layout(rect=[0,.055,1,.93]);fig.savefig("curve-research/game-shape.png",dpi=150)
