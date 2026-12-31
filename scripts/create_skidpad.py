"""Generate original flat diagnostic track assets; no car/physics tuning."""
from pathlib import Path
import math
import shutil
import xml.etree.ElementTree as ET

def generate(root):
    ix,iy,dx,dy,fx,fy,fa,corner_x,cy,ca,my=[84,-116,-5,-117,-99,-11,79,88,-11,-15,110]
    def move(start,ox,oy,x,y,angle):
        a=math.radians(angle)
        for index in range(start,len(vertices)):
            vx,z,vy=vertices[index]
            u,v=vx-ox,-vy-oy
            vertices[index]=(795+x+u*math.cos(a)-v*math.sin(a),z,-(195+y+u*math.sin(a)+v*math.cos(a)))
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
    for k,v in [('name','Drift School - Beginner Circle'),('category','circuit'),('author','Drift School'),('description','A compact circular campus with Donuts, Figure 8, Full Corner, and Manji.'),('copyright','Drift School contributors; GPL-2.0-or-later')]:string(h,k,v)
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
    for name,typ in [('school-skidpad-test-straight','str'),('return-left','lft'),('return-straight','str'),('start-left','lft')]:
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
        for i in range(120):
            a, b = i*math.tau/120, (i+1)*math.tau/120
            face([point(x+r*math.cos(t), y+r*math.sin(t), .015)
                  for r, t in [(radius-.15,a),(radius+.15,a),(radius+.15,b),(radius-.15,b)]], 1)

    # Ground-painted compact stroke lettering, with no texture/font dependency.
    glyphs = {
        '4': [[(.78,0),(.78,1),(0,.32),(1,.32)]],
        '1': [[(.2,.78),(.5,1),(.5,0)],[(.15,0),(.85,0)]],
        '2': [[(0,.78),(.18,1),(.82,1),(1,.78),(1,.6),(0,0),(1,0)]],
        '3': [[(0,1),(1,1),(.52,.52),(1,.52),(1,0),(0,0)]],
        'S': [[(1,1),(0,1),(0,.5),(1,.5),(1,0),(0,0)]],
        'T': [[(0,1),(1,1)],[(.5,1),(.5,0)]],
        'N': [[(0,0),(0,1),(1,0),(1,1)]],
        'D': [[(0,0),(0,1),(.65,1),(1,.75),(1,.25),(.65,0),(0,0)]],
        'F': [[(0,0),(0,1),(1,1)],[(0,.55),(.85,.55)]],
        'U': [[(0,1),(0,.15),(.15,0),(.85,0),(1,.15),(1,1)]],
        'L': [[(0,1),(0,0),(1,0)]],
        'C': [[(1,1),(0,1),(0,0),(1,0)]],
        'O': [[(0,0),(0,1),(1,1),(1,0),(0,0)]],
        'E': [[(1,1),(0,1),(0,0),(1,0)],[(0,.5),(.8,.5)]],
        'M': [[(0,0),(0,1),(.5,.5),(1,1),(1,0)]],
        'A': [[(0,0),(.5,1),(1,0)],[(.22,.43),(.78,.43)]],
        'J': [[(1,1),(1,.12),(.85,0),(.15,0),(0,.12),(0,.35)]],
        'I': [[(0,1),(1,1)],[(.5,1),(.5,0)],[(0,0),(1,0)]],
        ' ': [],
        'R': [[(0,0),(0,1),(1,1),(1,.5),(0,.5)],[(.5,.5),(1,0)]],
        'X': [[(0,0),(1,1)],[(0,1),(1,0)]],
        'P': [[(0,0),(0,1),(1,1),(1,.5),(0,.5)]],
        'W': [[(0,1),(.2,0),(.5,.65),(.8,0),(1,1)]],
        'G': [[(1,1),(0,1),(0,0),(1,0),(1,.48),(.55,.48)]],
        '8': [[(0,0),(1,0),(1,1),(0,1),(0,0)],[(0,.5),(1,.5)]],
    }

    def label(text, x, y):
        for i, char in enumerate(text):
            for polyline in glyphs[char]:
                for (ax, ay), (bx, by) in zip(polyline, polyline[1:]):
                    left = x + i*1.45
                    stripe(left+ax, y+ay*1.6, left+bx, y+by*1.6, .16, 1)

    signs = []
    def sign(text, x, y):
        label(text, x, y)
        width = 9
        signs.append((text.lower().replace(' ', '-'), x, y, width, 1.15, 3))
        for px in (x+.25, x+width-.25):
            face([point(px-.14,y,0),point(px+.14,y,0),
                  point(px+.14,y,1.15),point(px-.14,y,1.15)], 14)

    def cone(x, y, solid=False):
        body = 11 if solid else 3
        # Blue center cones also have physics contact in simuv5.
        face([point(x+dx, y+dy, .035) for dx, dy in
              [(-.27,-.27),(.27,-.27),(.27,.27),(-.27,.27)]], 4)
        for i in range(12):
            a, b = i*math.tau/12, (i+1)*math.tau/12
            for z0, r0, z1, r1, mat in [(.035,.21,.29,.125,body),
                                        (.29,.125,.43,.075,1),
                                        (.43,.075,.64,.025,body)]:
                face([point(x+r*math.cos(t), y+r*math.sin(t), z)
                      for r, t, z in [(r0,a,z0),(r0,b,z0),(r1,b,z1),(r1,a,z1)]], mat)
        face([point(x+.025*math.cos(i*math.tau/12), y+.025*math.sin(i*math.tau/12), .64)
              for i in range(12)], body)

    center_y = 200
    donut_x, crossover_x = 675, 835
    gears = [(12.5, '1ST'), (25, '2ND'), (50, '3RD')]
    start=len(vertices)
    for radius,gear in gears:
        ring(675,200,radius)
        label(gear,668,200+radius-4)
    stripe(623,200,727,200,.55,2)
    stripe(675,148,675,252,.55,2)
    cone(675,200)
    move(start,675,200,dx,dy,0)
    start=len(vertices)
    for radius,gear in gears:
        for side in (-1,1):
            x=835+radius*side
            ring(x,200,radius)
            label(gear,x-2,200+radius-4)
    stripe(822.5,200,847.5,200,.55,2)
    cone(822.5,200)
    cone(847.5,200)
    move(start,835,200,fx,fy,fa)
    start=len(vertices)
    # The coaching gates in school_station_coach.h use these world coordinates.
    def station_line(points, width, mat, height=.042, dashed=False):
        for i, (a, b) in enumerate(zip(points, points[1:])):
            if not dashed or i % 4 < 2:
                stripe(*a, *b, width, mat, height)

    # One U per gear, driven in either direction from its two approaches.
    for radius, half_width, gear, runup in ((12.6, 4.95, '1ST', 18.5), (28, 4.5, '2ND', 37), (50.4, 4.5, '3RD', 69.375)):
        def corner_path(r, grip=False):
            points = [(840-runup, 88-r)]
            for degrees in range(0, 181, 4):
                angle = math.radians(degrees)
                offset = 3.2*math.cos(2*angle) if grip else 0
                center_radius = r+offset-(3.2 if grip else 0)
                points.append((840+center_radius*math.sin(angle), 88-center_radius*math.cos(angle)))
            return points + [(840-runup, 88+r)]

        inner, outer = corner_path(radius-half_width), corner_path(radius+half_width)
        for i in range(len(inner)-1):
            material = 5 if i in (0,46) else 6 if i <= 4 or i >= 42 else 7
            face([point(*p, .018) for p in (inner[i], inner[i+1], outer[i+1], outer[i])], material)
        for edge in (inner, outer):
            station_line(edge, .20, 1)
            cone(*edge[0])
            cone(*edge[-1])
        station_line(corner_path(radius), .13, 2)
        # A shared ellipse meets both straights tangentially and clips the
        # inside at 90 degrees, so it reads the same in either direction.
        margin = half_width-1.25
        outside, inside = radius+margin, radius-margin
        guide = [(840-runup,88-outside)]
        for degrees in range(0,181,4):
            angle = math.radians(degrees)
            guide.append((840+inside*math.sin(angle),88-outside*math.cos(angle)))
        guide.append((840-runup,88+outside))
        station_line(guide,.18,9,.048)
        for side in (-1,1):
            flick = [(840+min(runup-1,31)*(t-1),
                      88+side*(radius+2.7*math.sin(math.pi*t)**2-1.9*t**4))
                     for t in (i/32 for i in range(33))]
            station_line(flick, .17, 10, .055, dashed=True)
            label(gear, 840-runup-7, 88+side*radius-1)
    # Match school_training.h. Keep the original approach and lateral guide.
    move(start,840,88,corner_x,cy,ca)
    start=len(vertices)
    manji_y = 310
    spacing = 25.3
    end = 695+8*spacing+20
    for i in range(9):
        cone(695+spacing*i, manji_y, solid=True)
    for x in (675, end):
        for dy in (-9, 9):
            cone(x, manji_y+dy)
        stripe(x, manji_y-9, x, manji_y+9, .18, 1)
    for dy in (-9, 9):
        stripe(675, manji_y+dy, end, manji_y+dy, .16, 1)
    manji_line = [(x, manji_y+5*math.cos((x-695)*math.pi/spacing)
                   * max(0, min(1, (x-675)/12, (end-x)/12)))
                  for x in [*range(675, math.ceil(end)), end]]
    stripe(675, manji_y, end, manji_y, .25, 2)
    station_line(manji_line, .18, 9)


    # The original flat track still supplies contact under the disk and its runoff.
    move(start,796.2,310,0,my,0)
    start=len(vertices)
    # Handbook page 7. Paint is visual only. Preserve the pavement physics.
    # Course centreline: straight, 18 m right turn and straight exit.
    def intro_point(s):
        t = min(math.pi/2, max(0, (s-27)/18))
        return (min(712,685+s)+18*math.sin(t),
                267+18*math.cos(t)-max(0,s-27-9*math.pi))
    for i in range(69):
        a, b = intro_point(i), intro_point(i+1)
        # Use shared radial edges so adjacent bands meet without flickering.
        def edge(d, side):
            x,y = intro_point(d)
            t = min(math.pi/2,max(0,(d-27)/18))
            return point(x+side*math.sin(t),y+side*math.cos(t),.024)
        mat = 17 if i<21 else 18 if i<32 else 19 if i<55 else 20
        face([edge(i,-4),edge(i+1,-4),edge(i+1,4),edge(i,4)],mat)
        if i%4==0:
            stripe(*a,*intro_point(i+2),.34,4,.045)
    label('1 SETUP',686,277)
    label('2 INITIATION',700,277)
    label('3 CONTROL',711,271)
    label('4 EXIT',716,255)
    move(start,707.5,269,ix,iy,-90)
    # Keep parking triggers in school_demo.h aligned with these rectangles.
    for name,x,y in [('4 PARTS',880.5,99.25),('DONUTS',814,133),('FIGURE 8',747,187),
                     ('MANJI 2ND',764,274),('FULL CORNER',801,200)]:
        # The intro bay sits alongside the Setup lettering. Keep the gap
        # between the right post and the painted strip open for the car.
        intro = name == '4 PARTS'
        if intro:
            sign(name,876,88.5)
            # A small two-sided header sits flush on the existing board.
            # No extra posts, bay trigger or lettering in the driving area.
            signs.append(('welcome', x-2.1, 88.5, 4.2, 3, 3.92))
        else:
            sign(name,x-4.5,y+7)
        w,h=(2.75,5) if intro else (2.5,4)
        for d in (-1,1):
            for width,mat,z in [(1.05,21,.013),(.51,22,.018),(.16,1,.025)]:
                stripe(x+w*d,y-h,x+w*d,y+h,width,mat,z)
                stripe(x-w,y+h*d,x+w,y+h*d,width,mat,z)
        label('P',x-.5,y-.8)
    # Green ground masks the unused diagnostic pavement without changing station grip.
    for i in range(96):
        a = i*math.tau/96
        b = (i+1)*math.tau/96
        def campus(r, t, z):
            return point(795+r*math.cos(t), 195+r*math.sin(t), z)
        face([point(795,195,.006), campus(190,a,.006), campus(190,b,.006)], 12)
        face([campus(r,t,.008) for r,t in [(185,a),(185.4,a),(185.4,b),(185,b)]], 2)
        if i % 3 == 0:
            x, z, neg_y = campus(199, a, 0)
            y = -neg_y
            for base, radius, height, mat in [(0,.45,3,14),(2,3.3,8,15),(4,2.6,11,15)]:
                for j in range(6):
                    c, d = j*math.tau/6, (j+1)*math.tau/6
                    face([point(x+radius*math.cos(c),y+radius*math.sin(c),base),
                          point(x+radius*math.cos(d),y+radius*math.sin(d),base),
                          point(x,y,height)], mat)
    # Reuse upstream Jarama asphalt unchanged, with source attribution.
    source=Path(root)/'speed-dreams-data/data/tracks/circuit/jarama'
    shutil.copy2(source/'tr-road1.png',dest/'road-asphalt.png')
    shutil.copy2(source/'README.txt',dest/'ASPHALT-SOURCE.txt')
    lines=['AC3Db','MATERIAL "asphalt" rgb 1 1 1 amb 0.7 0.7 0.7 emis 0 0 0 spec 0 0 0 shi 0 trans 0','MATERIAL "paint" rgb 0.9 0.9 0.75 amb 0.5 0.5 0.5 emis 0 0 0 spec 0 0 0 shi 0 trans 0','MATERIAL "yellow" rgb 1 0.78 0.02 amb 0.55 0.42 0.01 emis 0 0 0 spec 0 0 0 shi 0 trans 0','MATERIAL "cone orange" rgb 1 0.25 0.03 amb 0.55 0.14 0.01 emis 0 0 0 spec 0 0 0 shi 0 trans 0','MATERIAL "cone base" rgb 0.12 0.12 0.12 amb 0.1 0.1 0.1 emis 0 0 0 spec 0 0 0 shi 0 trans 0','OBJECT world','kids 5']
    station_materials = [["corner-setup",".18 .31 .44"],["corner-initiation",".69 .37 .12"],["corner-control",".18 .39 .32"],["corner-exit",".36 .27 .46"],["guide-grip",".49 .73 .78"],["guide-flick",".77 .43 .62"],["solid-cone-blue",".10 .37 .95"],["campus-pavement",".84 .86 .88"],["outer-ground",".23 .30 .18"],["tree-trunk",".32 .21 .13"],["evergreen",".16 .30 .20"],["sign",".95 .95 .95"]]
    station_materials.extend([('intro-setup','.025 .45 1'),('intro-initiation','.01 .96 1'),
                              ('intro-control','.06 .94 .2'),('intro-exit','1 .82 .02'),('bay-halo','.31 .52 .50'),('bay-light','.34 .89 .75')])
    materials = ('asphalt', 'paint', 'yellow-training-lines', 'orange-training-cones',
                 'dark-cone-bases') + tuple(name for name, _ in station_materials)
    lines = lines[:-2] + [
        f'MATERIAL "{name}" rgb {rgb} amb {rgb} emis 0 0 0 spec 0 0 0 shi 0 trans 0'
        for name, rgb in station_materials
    ]
    meshes = []
    for mat, name in enumerate(materials):
        selected = [refs for material, refs in faces if material == (0 if mat == 13 else mat)]
        if mat == 0: continue
        for start in range(0, len(selected), 128):
            meshes.append((mat, f'{name}-{start//128 + 1}', selected[start:start+128]))

    lines += ['OBJECT world', f'kids {len(meshes)+len(signs)}']
    total_indices = 0
    for mat, name, selected in meshes:
        # Small independently indexed meshes keep the legacy graphics loader
        # from accumulating a large vertex or triangle index array in one leaf.
        coords = {v: tuple(round(axis, 6) for axis in vertices[v])
                  for refs in selected for v in refs}
        points = list(dict.fromkeys(coords.values()))
        mapped = {point: i for i, point in enumerate(points)}
        total_indices += sum(3*(len(refs)-2) for refs in selected)
        lines += ['OBJECT poly', f'name "{name}"']
        # Tile the actual campus disk and the painted corner surfaces.
        if mat in (5,6,7,8,12):
            lines += ['texture "road-asphalt.png"']
        lines += [f'numvert {len(points)}'] + ['%.6f %.6f %.6f' % point for point in points]
        lines += [f'numsurf {len(selected)}']
        for refs in selected:
            lines += ['SURF 0x20', f'mat {mat}', f'refs {len(refs)}']
            lines += [f'{mapped[coords[v]]} {vertices[v][0]/5:.6f} {-vertices[v][2]/5:.6f}'
                      for v in refs]
        lines += ['kids 0']
    for key, x, y, width, bottom, top in signs:
        # Separate single-sided faces with outward winding and readable UVs.
        # In the AC file +Z points toward the observer on the lower-Y side.
        lines += ['OBJECT poly', f'name "campus-{key}"', f'texture "campus-{key}.png"',
                  'numvert 8']
        for start, finish, z in ((x, x+width, -y+.04), (x+width, x, -y-.04)):
            lines += [f'{start} {bottom} {z}', f'{finish} {bottom} {z}',
                      f'{finish} {top} {z}', f'{start} {top} {z}']
        lines += ['numsurf 2']
        for i in (0, 4):
            lines += ['SURF 0x00', 'mat 16', 'refs 4', f'{i} 0 0', f'{i+1} 1 0',
                      f'{i+2} 1 1', f'{i+3} 0 1']
        lines += ['kids 0']
        total_indices += 12
    if total_indices >= 32768:
        raise ValueError(f'Skid Pad exceeds the 16-bit signed triangle-index budget: {total_indices}')
    (dest/'school-skidpad.ac').write_text('\n'.join(lines)+'\n')
    (dest/'CMakeLists.txt').write_text('install(FILES school-skidpad.xml school-skidpad.ac road-asphalt.png ASPHALT-SOURCE.txt DESTINATION ${datadir}/tracks/circuit/school-skidpad)\n')
    parent=dest.parent/'CMakeLists.txt'
    old=parent.read_text()
    if 'add_subdirectory(school-skidpad)' not in old:parent.write_text(old+'\nadd_subdirectory(school-skidpad)\n')
    return dest

if __name__=='__main__':
    import sys
    print(generate(sys.argv[1] if len(sys.argv)>1 else Path(__file__).resolve().parents[1]/'upstream'))




