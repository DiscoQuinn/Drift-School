"""Replay v11 Z35 logs through current helper, with fixed recorded contacts.
Requires g++ (or CXX), standard Python only. Does NOT predict a new car path.
Example: python replay_steering.py /path/drift-v11-*.csv.gz > replay.csv
Uses logged Z35 geometry 2.64m wheelbase/-1.57m signed track, +/-0.1deg toe.
"""
import csv,gzip,io,os,pathlib,subprocess,sys,tempfile
source=pathlib.Path(__file__).with_suffix('.cpp')
with gzip.open(sys.argv[1],'rt') as f:
 rows=list(csv.DictReader(l for l in f if not l.startswith('#')))
start=float(rows[0]['sim_s']);samples=[];last=None
for row in rows:
 t=float(row['sim_s'])
 if last is not None and t-last<.019999:continue
 dt=.02 if last is None else t-last;last=t
 values=[t-start,dt,float(rows[0]['helper3']),row['helper3'],row['helper5']]
 for w in ['FR','FL']:values += [row[w+'_vx_m_s'],row[w+'_vy_m_s'],row[w+'_Fz_N'],int(float(row[w+'_contact'])>0)]
 samples.append(' '.join(map(str,values)))
with tempfile.TemporaryDirectory() as temp:
 binary=str(pathlib.Path(temp)/'replay')
 subprocess.run([os.environ.get('CXX','g++'),'-std=c++11','-O2',str(source),'-o',binary],check=True)
 result=subprocess.run([binary],input='\n'.join(samples),text=True,capture_output=True,check=True)
 sys.stdout.write(result.stdout)
