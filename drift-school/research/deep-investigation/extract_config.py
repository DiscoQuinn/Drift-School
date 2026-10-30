"""Extract selected recorded effective config sections; preserve units, do not guess conversions."""
import gzip,sys,json,xml.etree.ElementTree as ET
with gzip.open(sys.argv[1],'rt') as f: xml='\n'.join(l[len('# car_config '):].rstrip() for l in f if l.startswith('# car_config '))
r=ET.fromstring(xml);out={}
for sec in r.findall('section'):
 n=sec.get('name','')
 if any(x in n for x in ['Wheel','Suspension','Anti-Roll','Features']) or n=='Car':
  out[n]=[dict(a.attrib) for a in sec if a.tag in ['attnum','attstr']]
print(json.dumps(out,indent=2))
