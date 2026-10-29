"""Generate original flat diagnostic track assets; no car/physics tuning."""
from pathlib import Path
import math
import xml.etree.ElementTree as ET

def generate(root):
    dest=Path(root)/'speed-dreams-data/data/tracks/circuit/school-skidpad'
    dest.mkdir(parents=True,exist_ok=True)
    params=ET.Element('params',name='school-skidpad',type='param',mode='mw')
    def section(parent,name): return ET.SubElement(parent,'section',name=name)
    def num(parent,name,value,unit=None):
        a=dict(name=name,val=str(value))
        if unit:a['unit']=unit
        ET.SubElement(parent,'attnum',a)
    def string(parent,name,value):ET.SubElement(parent,'attstr',name=name,val=value)
    h=section(params,'Header')
    for k,v in [('name','Drift School - Large Flat Skidpad'),('category','circuit'),('author','Drift School'),('description','400m wide asphalt, 600m straight test area; painted radii 25/50/75/100/150m. Flat, uniform surface.'),('copyright','Drift School contributors; GPL-2.0-or-later')]:string(h,k,v)
    num(h,'version',4)
    g=section(params,'Graphic');string(g,'3d description','school-skidpad.ac')
    for c in 'RGB':num(g,'background color '+c,.45)
    surf=section(section(params,'Surfaces'),'school-asphalt')
    for k,v in [('friction',1),('rolling resistance',.001),('roughness',0),('roughness wavelength',1),('bump size',0)]:num(surf,k,v)
    grid=section(params,'Starting Grid');num(grid,'rows',1);num(grid,'distance to start',-300,'m');num(grid,'initial height',.2,'m')
    main=section(params,'Main Track');num(main,'width',400,'m');string(main,'surface','school-asphalt');num(main,'profil steps length',5,'m')
    for side in ['Left','Right']:
        for kind in ['Side','Border','Barrier']:
            s=section(main,side+' '+kind);num(s,'width',0,'m');num(s,'height',0,'m');string(s,'surface','school-asphalt')
    segs=section(main,'Track Segments')
    for name,typ in [('test-straight','str'),('return-left','lft'),('return-straight','str'),('start-left','lft')]:
        s=section(segs,name);string(s,'type',typ);num(s,'z start',0,'m');num(s,'z end',0,'m');num(s,'banking start',0,'deg');num(s,'banking end',0,'deg')
        if typ=='str':num(s,'lg',600,'m')
        else:num(s,'radius',300,'m');num(s,'arc',180,'deg')
    ET.indent(params)
    ET.ElementTree(params).write(dest/'school-skidpad.xml',encoding='utf-8',xml_declaration=True)
    # Track reader starts right edge at y=0, left edge at y=400;
    # normalizes x by +500 after the closing left turn. AC3D uses x,z,-y.
    faces=[];vertices=[]
    def quad(points,mat):
        start=len(vertices);vertices.extend(points);faces.append((mat,list(range(start,start+4))))
    def point(x,y,z=0):return (x,z,-y)
    for x0,y0,x1,y1 in [(500,0,1100,400),(500,600,1100,1000)]:
        quad([point(x0,y0),point(x1,y0),point(x1,y1),point(x0,y1)],0)
    for cx,first in [(1100,-math.pi/2),(500,math.pi/2)]:
        for i in range(180):
            a=first+i*math.pi/180;b=first+(i+1)*math.pi/180
            quad([point(cx+r*math.cos(t),500+r*math.sin(t)) for r,t in [(100,a),(500,a),(500,b),(100,b)]],0)
    for radius in [25,50,75,100,150]:
        for i in range(360):
            a=i*math.tau/360;b=(i+1)*math.tau/360
            quad([point(800+r*math.cos(t),200+r*math.sin(t),.012) for r,t in [(radius-.15,a),(radius+.15,a),(radius+.15,b),(radius-.15,b)]],1)
    lines=['AC3Db','MATERIAL "asphalt" rgb 0.24 0.25 0.27 amb 0.3 0.3 0.3 emis 0 0 0 spec 0 0 0 shi 0 trans 0','MATERIAL "paint" rgb 0.9 0.9 0.75 amb 0.5 0.5 0.5 emis 0 0 0 spec 0 0 0 shi 0 trans 0','OBJECT world','kids 1','OBJECT poly','name "skidpad"',f'numvert {len(vertices)}']
    lines += ['%.6f %.6f %.6f'%v for v in vertices]
    lines += [f'numsurf {len(faces)}']
    for mat,refs in faces:
        lines += ['SURF 0x20',f'mat {mat}','refs 4']+[f'{v} 0 0' for v in refs]
    lines+=['kids 0']
    (dest/'school-skidpad.ac').write_text('\n'.join(lines)+'\n')
    (dest/'CMakeLists.txt').write_text('install(FILES school-skidpad.xml school-skidpad.ac DESTINATION ${datadir}/tracks/circuit/school-skidpad)\n')
    parent=dest.parent/'CMakeLists.txt'
    old=parent.read_text()
    if 'add_subdirectory(school-skidpad)' not in old:parent.write_text(old+'\nadd_subdirectory(school-skidpad)\n')
    return dest

if __name__=='__main__':
    import sys
    print(generate(sys.argv[1] if len(sys.argv)>1 else Path(__file__).resolve().parents[1]/'upstream'))
