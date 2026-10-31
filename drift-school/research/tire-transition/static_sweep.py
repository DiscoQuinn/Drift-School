"""Isolate static combined-slip allocation. No transient dynamics or calibration.
Normalized by common force scale (mu*Fz*surface etc), Ca15/R.5/E.7.
"""
import math,json
C=2-2*math.asin(.5)/math.pi;B=15/C;E=.7
def fy(alpha,kappa):
 sy=math.sin(math.radians(alpha));sx=-kappa
 slip=math.hypot(sx,sy)
 if slip==0:return 0.
 f=math.sin(C*math.atan(B*slip*(1-E)+E*math.atan(B*slip)))
 return -f*sy/slip
out=[]
for alpha in [-5,-20,-35]:
 for k in [-.5,-.2,-.1,0,.1,.2,.5,1.]:
  eps=1e-5
  out.append(dict(alpha_deg=alpha,kappa=k,Fy_normalized=fy(alpha,k),dFy_dkappa=(fy(alpha,k+eps)-fy(alpha,k-eps))/(2*eps)))
for a in [-35,-20,-5]:
 for k in [.1,.5,1]:
  assert abs(fy(a,k)-fy(a,-k))<1e-12
  assert abs(fy(a,k)+fy(-a,k))<1e-12
print(json.dumps(out,indent=2))
