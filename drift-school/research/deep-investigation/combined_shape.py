"""Normalized existing combined-slip force shape, not a replacement or calibrated tire.
Illustrative parameters Ca15/Rfactor.5/E.7 (not upstream defaults); excludes load, mu, camber, initial force and dynamics.
"""
import math,json
C=2-2*math.asin(.5)/math.pi;B=15/C;E=.7
out=[]
for sy in [.05,.1,.2,.4]:
 for sx in [0,.05,.1,.2,.4,.8,1.2]:
  s=math.hypot(sx,sy);F=math.sin(C*math.atan(B*s*(1-E)+E*math.atan(B*s)))
  out.append(dict(sx=sx,sy=sy,total=F,longitudinal=F*sx/s,lateral=F*sy/s))
print(json.dumps(out,indent=2))
