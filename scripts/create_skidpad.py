"""Generate original flat diagnostic track assets; no car/physics tuning."""
from pathlib import Path
import math
import shutil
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
    for k,v in [('name','Drift School - Large Flat Skidpad'),('category','circuit'),('author','Drift School'),('description','400m wide asphalt, 600m straight test area; painted 1st-, 2nd-, and 3rd-gear donut and figure-eight exercises. Flat, uniform surface.'),('copyright','Drift School contributors; GPL-2.0-or-later')]:string(h,k,v)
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
    def face(points, mat):
        start = len(vertices)
        vertices.extend(points)
        faces.append((mat, list(range(start, start + len(points)))))
    def point(x,y,z=0):return (x,z,-y)
    for x0,y0,x1,y1 in [(500,0,1100,400),(500,600,1100,1000)]:
        face([point(x0,y0),point(x1,y0),point(x1,y1),point(x0,y1)],0)
    for cx,first in [(1100,-math.pi/2),(500,math.pi/2)]:
        for i in range(180):
            a=first+i*math.pi/180;b=first+(i+1)*math.pi/180
            face([point(cx+r*math.cos(t),500+r*math.sin(t)) for r,t in [(100,a),(500,a),(500,b),(100,b)]],0)
    def stripe(x0, y0, x1, y1, width, mat, height=.025):
        length = math.hypot(x1 - x0, y1 - y0)
        dx, dy = (y0 - y1) * width / (2 * length), (x1 - x0) * width / (2 * length)
        face([point(x0+dx, y0+dy, height), point(x0-dx, y0-dy, height),
              point(x1-dx, y1-dy, height), point(x1+dx, y1+dy, height)], mat)

    def ring(x, y, radius):
        for i in range(360):
            a, b = i*math.tau/360, (i+1)*math.tau/360
            face([point(x+r*math.cos(t), y+r*math.sin(t), .015)
                  for r, t in [(radius-.15,a),(radius+.15,a),(radius+.15,b),(radius-.15,b)]], 1)

    # Ground-painted compact stroke lettering, with no texture/font dependency.
    glyphs = {
        '1': [[(.2,.78),(.5,1),(.5,0)],[(.15,0),(.85,0)]],
        '2': [[(0,.78),(.18,1),(.82,1),(1,.78),(1,.6),(0,0),(1,0)]],
        '3': [[(0,1),(1,1),(.52,.52),(1,.52),(1,0),(0,0)]],
        'S': [[(1,1),(0,1),(0,.5),(1,.5),(1,0),(0,0)]],
        'T': [[(0,1),(1,1)],[(.5,1),(.5,0)]],
        'N': [[(0,0),(0,1),(1,0),(1,1)]],
        'D': [[(0,0),(0,1),(.65,1),(1,.75),(1,.25),(.65,0),(0,0)]],
        'R': [[(0,0),(0,1),(1,1),(1,.5),(0,.5)],[(.5,.5),(1,0)]],
    }

    def label(text, x, y):
        for i, char in enumerate(text):
            for polyline in glyphs[char]:
                for (ax, ay), (bx, by) in zip(polyline, polyline[1:]):
                    left = x + i*1.45
                    stripe(left+ax, y+ay*1.6, left+bx, y+by*1.6, .16, 1)

    def cone(x, y):
        # Graphics model only. No track-object or physics collision entry.
        face([point(x+dx, y+dy, .035) for dx, dy in
              [(-.27,-.27),(.27,-.27),(.27,.27),(-.27,.27)]], 4)
        for i in range(12):
            a, b = i*math.tau/12, (i+1)*math.tau/12
            for z0, r0, z1, r1, mat in [(.035,.21,.29,.125,3),
                                        (.29,.125,.43,.075,1),
                                        (.43,.075,.64,.025,3)]:
                face([point(x+r*math.cos(t), y+r*math.sin(t), z)
                      for r, t, z in [(r0,a,z0),(r0,b,z0),(r1,b,z1),(r1,a,z1)]], mat)
        face([point(x+.025*math.cos(i*math.tau/12), y+.025*math.sin(i*math.tau/12), .64)
              for i in range(12)], 3)

    center_y = 200
    donut_x, crossover_x = 800, 985
    gears = [(12.5, '1ST'), (25, '2ND'), (50, '3RD')]
    for radius, gear in gears:
        ring(donut_x, center_y, radius)
        label(gear, donut_x-7, center_y+radius-4)
        for direction in (-1, 1):
            figure_x = crossover_x + direction*radius
            ring(figure_x, center_y, radius)
            label(gear, figure_x-2, center_y+radius-4)
    stripe(donut_x-52, center_y, donut_x+52, center_y, .55, 2)
    stripe(donut_x, center_y-52, donut_x, center_y+52, .55, 2)
    stripe(crossover_x-12.5, center_y, crossover_x+12.5, center_y, .55, 2)
    for x in (donut_x, crossover_x-12.5, crossover_x+12.5):
        cone(x, center_y)
    # Reuse upstream Jarama asphalt unchanged, with source attribution.
    source=Path(root)/'speed-dreams-data/data/tracks/circuit/jarama'
    shutil.copy2(source/'tr-road1.png',dest/'road-asphalt.png')
    shutil.copy2(source/'README.txt',dest/'ASPHALT-SOURCE.txt')
    lines=['AC3Db','MATERIAL "asphalt" rgb 1 1 1 amb 0.7 0.7 0.7 emis 0 0 0 spec 0 0 0 shi 0 trans 0','MATERIAL "paint" rgb 0.9 0.9 0.75 amb 0.5 0.5 0.5 emis 0 0 0 spec 0 0 0 shi 0 trans 0','MATERIAL "yellow" rgb 1 0.78 0.02 amb 0.55 0.42 0.01 emis 0 0 0 spec 0 0 0 shi 0 trans 0','MATERIAL "cone orange" rgb 1 0.25 0.03 amb 0.55 0.14 0.01 emis 0 0 0 spec 0 0 0 shi 0 trans 0','MATERIAL "cone base" rgb 0.12 0.12 0.12 amb 0.1 0.1 0.1 emis 0 0 0 spec 0 0 0 shi 0 trans 0','OBJECT world','kids 5']
    for mat,name in enumerate(('asphalt','paint','yellow-training-lines','orange-training-cones','dark-cone-bases')):
        selected=[refs for material,refs in faces if material==mat]
        used=[v for refs in selected for v in refs]
        mapped={v:i for i,v in enumerate(used)}
        lines+=['OBJECT poly',f'name "{name}"']
        if mat==0:lines+=['texture "road-asphalt.png"']
        lines+=[f'numvert {len(used)}']+['%.6f %.6f %.6f'%vertices[v] for v in used]
        lines+=[f'numsurf {len(selected)}']
        for refs in selected:
            lines+=['SURF 0x20',f'mat {mat}',f'refs {len(refs)}']
            # Four-meter world-space repetition gives visible aggregate motion;
            # the continuous UV frame prevents stretching over the huge plane.
            lines += [f'{mapped[v]} {vertices[v][0]/4:.6f} {-vertices[v][2]/4:.6f}' for v in refs]
        lines+=['kids 0']
    (dest/'school-skidpad.ac').write_text('\n'.join(lines)+'\n')
    (dest/'CMakeLists.txt').write_text('install(FILES school-skidpad.xml school-skidpad.ac road-asphalt.png ASPHALT-SOURCE.txt DESTINATION ${datadir}/tracks/circuit/school-skidpad)\n')
    parent=dest.parent/'CMakeLists.txt'
    old=parent.read_text()
    if 'add_subdirectory(school-skidpad)' not in old:parent.write_text(old+'\nadd_subdirectory(school-skidpad)\n')
    return dest

if __name__=='__main__':
    import sys
    print(generate(sys.argv[1] if len(sys.argv)>1 else Path(__file__).resolve().parents[1]/'upstream'))
