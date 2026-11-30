// Extract the shipped road mesh in simulation-world metres (AC3D x, -z).
const fs = require('node:fs');
const [meshPath, outputPath] = process.argv.slice(2);
const mesh = fs.readFileSync(meshPath, 'utf8');
const strips = [];
for (const match of mesh.matchAll(/name "TKMN(\d+)"\r?\ntexture "road1\.png" base[\s\S]*?numvert (\d+)\r?\n([\s\S]*?)numsurf /g)) {
    const vertices = match[3].trim().split(/\r?\n/).map(line => line.trim().split(/\s+/).slice(0, 3).map(Number));
    if (vertices.length !== +match[2] || vertices.length % 2) throw new Error('Invalid road strip');
    strips.push({id: +match[1], vertices});
}
strips.sort((a,b) => a.id-b.id);
if (strips.length < 40 || strips[0].id !== 0) throw new Error('Olsen road strips are incomplete');
const distance = (a,b) => Math.hypot(a.x-b.x,a.y-b.y);
const rows = [];
const point = ([x,z,y]) => ({x,y:-y,z});
for (const strip of strips) {
    for (let i=0;i<strip.vertices.length;i+=2) {
        const left=point(strip.vertices[i]), right=point(strip.vertices[i+1]);
        const world={x:(left.x+right.x)/2,y:(left.y+right.y)/2,z:(left.z+right.z)/2};
        const previous=rows.at(-1);
        if (previous && distance(previous,world)<.03) continue;
        if (previous && distance(previous,world)>8) throw new Error('Gap in road mesh '+strip.id);
        rows.push({...world,s:previous?previous.s+distance(previous,world):0,left,right});
    }
}
const seam = distance(rows[0],rows.at(-1));
if (seam>8) throw new Error('Road mesh does not close: '+seam);
const length = rows.at(-1).s+seam;
if(seam<.03) rows.pop();
const n = rows.length;
const at = j => rows[(j+n)%n];
const turn = rows.map((p,i) => {
    const a=at(i-2),b=at(i+2);
    const h=Math.atan2(p.y-a.y,p.x-a.x), k=Math.atan2(b.y-p.y,b.x-p.x);
    return Math.atan2(Math.sin(k-h),Math.cos(k-h));
});
const smooth = (a,b,t) => a+(b-a)*t*t*(3-2*t);
const interpolate = (keys,values,s) => {
    for(let i=1;i<keys.length;i++) if(s<=keys[i])
        return smooth(values[i-1],values[i],(s-keys[i-1])/(keys[i]-keys[i-1]));
    return values.at(-1);
};
const patches=[];
let start=-1;
for(let i=0;i<=n;i++){
    if(i<n && Math.abs(turn[i])>.11){
        if(start>=0 && Math.sign(turn[start])!==Math.sign(turn[i])){
            if(i-start>=3) patches.push([start,i-1]);
            start=i;
        } else if(start<0) start=i;
    } else if(start>=0){
        if(i-start>=3) patches.push([start,i-1]);
        start=-1;
    }
}
const guides={handbrake:[],flick:[]};
for(let j=0;j<patches.length;j++){
    const [a,b]=patches[j];
    const enter=rows[a].s, exit=rows[b].s, sign=Math.sign(turn[a]);
    const start=Math.max(0,enter-24,j?(rows[patches[j-1][1]].s+enter)/2:0);
    const end=Math.min(length,exit+14,j+1<patches.length?(exit+rows[patches[j+1][0]].s)/2:length);
    const apex=enter+.55*(exit-enter);
    const keys=[start,start+.40*(enter-start),enter,apex,end];
    const paths={handbrake:[-2,-2.6,-2.8,2.45,-2.4],flick:[.8,1.2,-3.4,2.95,-3.05]};
    for(const [name,values] of Object.entries(paths)){
        const path=rows.filter(p=>p.s>=start && p.s<=end).map(p=>{
            const lw=distance(p,p.left), rw=distance(p,p.right);
            const offset=Math.max(-rw+1.8,Math.min(lw-1.8, sign*interpolate(keys,values,p.s)));
            return {s:p.s,d:offset,x:p.x+offset*(p.left.x-p.x)/lw,y:p.y+offset*(p.left.y-p.y)/lw,z:p.z};
        });
        if(path.length>1)guides[name].push(path);
    }
}
const result={track:"summer-olsen-school",units:"m",length,coordinates:"Simulation world X/Y, Z up; s from start along driving direction; positive d toward left road edge.",rows,guides};
fs.writeFileSync(outputPath,JSON.stringify(result));
if(process.argv.includes('--paint')){
    const materials = ['MATERIAL "DS handbrake blue" rgb .03 .51 1 amb .03 .51 1 emis .03 .25 .7 spec 0 0 0 shi 0 trans 0',
                       'MATERIAL "DS flick pink" rgb 1 .03 .54 amb 1 .03 .54 emis .65 .01 .25 spec 0 0 0 shi 0 trans 0'];
    const index=(mesh.match(/^MATERIAL /gm)||[]).length;
    const model=mesh.replace(/OBJECT world\r?\nkids (\d+)/,(_,count)=>materials.join('\n')+'\nOBJECT world\nkids '+(+count+2));
    let extra='';
    for(const [kind,routes] of Object.entries(guides)){
        const vertices=[],faces=[];
        for(const route of routes)for(let j=1;j<route.length;j++){
            if(kind==='flick' && j%3===0)continue;
            const a=route[j-1],b=route[j],d=distance(a,b);
            if(d<.01)continue;
            const ox=(b.y-a.y)*.13/d,oy=(a.x-b.x)*.13/d;
            const z=kind==='flick'?.026:.021;
            faces.push(vertices.length);
            vertices.push([a.x+ox,a.z+z,-a.y-oy],[a.x-ox,a.z+z,-a.y+oy],
                          [b.x-ox,b.z+z,-b.y+oy],[b.x+ox,b.z+z,-b.y-oy]);
        }
        extra += ['OBJECT poly','name "drift-school-'+kind+'"','numvert '+vertices.length,
            ...vertices.map(v=>v.map(x=>x.toFixed(6)).join(' ')),'numsurf '+faces.length,
            ...faces.flatMap(v=>['SURF 0x20','mat '+(index+Number(kind==='flick')),'refs 4',...Array.from({length:4},(_,i)=>(v+i)+' 0 0')]),'kids 0',''].join('\n');
    }
    fs.writeFileSync(meshPath,model.trimEnd()+'\n'+extra);
}
console.log(rows.length+' surveyed road cross-sections, '+length.toFixed(1)+' m, '+patches.length+' guide sections');