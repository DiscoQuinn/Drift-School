"""Reproduce audited equations, not a real tire or whole-game validation."""
import math
C=2-2*math.asin(.5)/math.pi
B=15/C
E=.7
def force(angle,road=10,tread=20):
    a=math.radians(angle)
    vx=road*math.cos(a)
    sx=(vx-tread)/abs(vx)
    sy=math.sin(a)
    slip=math.hypot(sx,sy)
    q=B*min(slip,150)
    envelope=math.sin(C*math.atan(q*(1-E)+E*math.atan(q)))
    return vx,sx,envelope*sy/slip
print("road magnitude 10m/s, tread 20m/s, frozen normalizing mu/load/camber")
for angle in [10,30,60,80,89]:
    vx,sx,fy=force(angle)
    print("slip angle %2d: along tire %.4f m/s, slip ratio %.4f, normalized lateral force %.5f"%(angle,vx,sx,fy))
m,k,length,width=1277,.7,4.3,1.82
izz=m*k*k*(length*length+width*width)/12
print("Z35 calculated dry configured Izz",izz)
print("reference k=1 box (NOT measured real Z35)",izz/(k*k))
print("primary steering lock deg",45)
print("opposite wheel at lock deg",math.degrees(math.atan2(2.64,2.64+1.545)))
assert force(80)[2]<force(30)[2]/4
assert abs(izz-1136.867979333333)<1e-6
