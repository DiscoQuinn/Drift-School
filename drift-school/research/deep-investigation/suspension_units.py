"""Reproduce checkpoint17 numeric parser/suspension sanity calculation. Not a coupled vehicle simulation."""
import math,json
out=[]
for axle,ratio,bump,share in [('front',1.55,310,.53),('rear',1.5,320,.47)]:
    unit=.45359237/.0254
    k=1400*unit*ratio**2;c=bump*unit*ratio**2;m=1277*share/2
    out.append(dict(axle=axle,parser_factor=unit,k_local=k,c_local=c,assumed_mass=m,uncoupled_hz=math.sqrt(k/m)/(2*math.pi),slow_bump_zeta=c/(2*math.sqrt(k*m))))
print(json.dumps(out,indent=2))
