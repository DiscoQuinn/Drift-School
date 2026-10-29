"""Read-only v10 log audit. Standard library only; no game modifications.
Usage: python thermal_spin_audit.py LOG.csv.gz [LOG2.csv.gz ...]
Thermal factors exclude wear/graining and assume ambient=20 C unless supplied.
"""
import argparse,csv,gzip,hashlib,io,json,math,xml.etree.ElementTree as ET

def thermal_factor(temp,optimum=80,ambient=20):
    minimum=optimum-20
    if temp<minimum:
        di=(temp-minimum)/(minimum-ambient)+(temp-ambient)/(ambient-minimum)*.125
    elif temp<=optimum:
        di=(temp-optimum)/(optimum-minimum)*.125
    else:
        di=(temp-optimum)/(optimum-ambient)
    return 1-.25*min(di*di,1)

def audit(path):
    raw=open(path,'rb').read()
    text=gzip.decompress(raw).decode('utf8')
    root=ET.fromstring('\n'.join(l[13:] for l in text.splitlines() if l.startswith('# car_config ')))
    rows=[{k:float(v) for k,v in r.items()} for r in csv.DictReader(l for l in text.splitlines() if not l.startswith('#'))]
    start=rows[0]['sim_s']
    params={}
    for name in ['Front Right Wheel','Rear Right Wheel','Front Left Wheel','Rear Left Wheel']:
        section=root.find("section[@name='%s']"%name)
        params[name]={x.get('name'):x.get('val') for x in section if x.get('name') in ['tire width','tire height-width ratio','inertia','stiffness']}
    event=[]
    for r in rows:
        elapsed=r['sim_s']-start
        if 10.8<=elapsed<=11.7:
            item={'elapsed_s':elapsed,'drift_deg':math.degrees(r['drift_rad']),'yaw_deg_s':math.degrees(r['yaw_rate_rad_s']),'steer_cmd_deg':r['helper3']}
            for w in ['RR','RL']:
                item[w+'_spin_excess_m_s']=r[w+'_tread_m_s']-r[w+'_road_along_m_s']
                item[w+'_local_slip_deg']=math.degrees(math.atan2(r[w+'_vy_m_s'],r[w+'_vx_m_s'])-r[w+'_angle_rad'])
                item[w+'_temp_C']=r[w+'_temp_K']-273.15
            event.append(item)
    return {'file':path,'sha256':hashlib.sha256(raw).hexdigest(),'samples':len(rows),'duration_s':rows[-1]['sim_s']-start,'wheel_config':params,'window_10_8_to_11_7_s':event}

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('logs',nargs='*');p.add_argument('--ambient',type=float,default=20);args=p.parse_args()
    assert abs(thermal_factor(80)-1)<1e-12
    assert abs(thermal_factor(116)-.91)<1e-12
    assert thermal_factor(146)==.75
    print(json.dumps({'assumed_ambient_C':args.ambient,'temperature_only_curve':{str(t):thermal_factor(t,ambient=args.ambient) for t in [30,60,80,92,116,120,146]},'logs':[audit(path) for path in args.logs]},indent=2))
