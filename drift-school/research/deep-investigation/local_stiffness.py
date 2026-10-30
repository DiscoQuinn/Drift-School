"""Illustrative local sensitivity of existing normalized force curve, not calibrated tire data."""
import math,json
C=2-2*math.asin(.5)/math.pi;B=15/C;E=.7
rows=[]
for deg in [0,.5,1,2,3,4,5,8,12,20,35,45]:
 sy=math.sin(math.radians(deg));F=math.sin(C*math.atan(B*sy*(1-E)+E*math.atan(B*sy)))
 rows.append(dict(slip_deg=deg,normalized_lateral=F,example_force_N=F*1.3*4000))
print(json.dumps({'Ca':15,'RFactor':.5,'E':.7,'illustrative_mu':1.3,'illustrative_Fz_N':4000,'zero_slip_slope_N_per_deg':15*1.3*4000*math.pi/180,'rows':rows},indent=2))
