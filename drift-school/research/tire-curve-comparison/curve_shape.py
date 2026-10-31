"""Static common-scale shape only; not full effective force or measured data.
Reproduce: python curve_shape.py > curve-shape.csv
Ca15/R.5/E.7. Positive force magnitudes; forward rolling, no load scaling.
"""
import math,csv,sys
C=2-2*math.asin(.5)/math.pi
B=15/C
def force(a,k):
    sy=math.sin(math.radians(a));s=math.hypot(k,sy)
    if s<=1e-6:return 0.,0.
    f=math.sin(C*math.atan(B*s*.3+.7*math.atan(B*s)))
    return f*k/s,f*sy/s
w=csv.writer(sys.stdout);w.writerow(["alpha_deg","drive_slip_ratio","Fx_common_scale","Fy_common_scale"])
for a in [0,3,6,10,20,35,45]:
    for i in range(201):
        k=i/100
        x,y=force(a,k);w.writerow([a,k,x,y])
assert abs(force(6,.2)[1]-force(6,-.2)[1])<1e-12
