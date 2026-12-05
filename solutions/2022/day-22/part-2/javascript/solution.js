// 2022 Day 22 Part 2: Monkey Map
// Original story: https://adventofcode.com/2022/day/22
// Problem: Walk folded cube.
// Approach: Infer face size/net orientations in 3D; map edge coordinates and headings to adjacent face, then simulate.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART=2;
const fs=require('node:fs'),lines=fs.readFileSync('input.txt','utf8').trimEnd().split(/\r?\n/), path=lines.pop().trim();
lines.pop();
const key=(r,c)=>r+','+c;
const g=new Map(), points=[];
lines.forEach((row,r)=>[...row].forEach((ch,c)=>{if(ch==='.'||ch==='#'){g.set(key(r,c),ch);points.push([r,c]);}}));
let r=points[0][0],c=points.find(([a,b])=>a===r&&g.get(key(a,b))==='.')[1],d=0;
const dirs=[[0,1],[1,0],[0,-1],[-1,0]];
const h=lines.length,w=Math.max(...lines.map(s=>s.length)),mod=(a,n)=>(a%n+n)%n;
let warp;
if(PART===2){
 let offR=Infinity,offC=Infinity;for(const [a,b] of points){offR=Math.min(offR,a);offC=Math.min(offC,b);}
 const n=Math.floor(Math.sqrt(points.length/6));if(!n||6*n*n!==points.length)throw Error('map is not six equal square faces');
 const face=(r,c)=>[Math.floor((r-offR)/n),Math.floor((c-offC)/n)],area=new Map();
 for(const p of points){const f=key(...face(...p));area.set(f,(area.get(f)||0)+1);}
 if(area.size!==6||[...area.values()].some(x=>x!==n*n))throw Error('incomplete cube faces');
 const start=face(r,c), ori=new Map([[key(...start),[[1,0,0],[0,1,0],[0,0,1]]]]), q=[start];
 const neg=v=>v.map(x=>-x), eq=(a,b)=>a.join(',')===b.join(',');
 for(let head=0;head<q.length;head++){
  const [y,x]=q[head],[u,v,w]=ori.get(key(y,x)),o=[[neg(w),v,u],[u,neg(w),v],[w,v,neg(u)],[u,w,neg(v)]];
  dirs.forEach(([a,b],i)=>{const k=key(y+a,x+b);if(!area.has(k))return;
   if(ori.has(k)){if(!eq(ori.get(k).flat(),o[i].flat()))throw Error('inconsistent cube fold');}
   else{ori.set(k,o[i]);q.push([y+a,x+b]);}});
 }
 const byNormal=new Map(q.map(f=>[ori.get(key(...f))[2].join(','),f]));
 if(byNormal.size!==6)throw Error('not a cube net');
 warp=(r,c,d)=>{
  const [u,v,w]=ori.get(key(...face(r,c))), f=byNormal.get([u,v,neg(u),neg(v)][d].join(','));
  const [a,b]=ori.get(key(...f)),nd=[a,b,neg(a),neg(b)].findIndex(x=>eq(x,neg(w)));
  if(nd<0)throw Error('invalid heading');
  const oldAxis=d%2?u:v,newAxis=nd%2?a:b;
  let t=d%2?(c-offC)%n:(r-offR)%n;
  if(eq(newAxis,neg(oldAxis)))t=n-1-t;else if(!eq(newAxis,oldAxis))throw Error('mismatched edge axes');
  const [y,x]=[[t,0],[0,t],[t,n-1],[n-1,t]][nd];
  return [offR+f[0]*n+y,offC+f[1]*n+x,nd];
 };
}
for(const token of path.match(/\d+|[LR]/g)||[]){
 if(token==='L'||token==='R'){d=mod(d+(token==='R'?1:-1),4);continue;}
 for(let i=0;i<Number(token);i++){
  const [dy,dx]=dirs[d];let y=r+dy,x=c+dx,nd=d;
  if(!g.has(key(y,x))){
   if(PART===2)[y,x,nd]=warp(r,c,d);
   else{while(!g.has(key(mod(y,h),mod(x,w)))){y+=dy;x+=dx;}y=mod(y,h);x=mod(x,w);}
  }
  if(g.get(key(y,x))==='#')break;
  r=y;c=x;d=nd;
 }
}
console.log(1000*(r+1)+4*(c+1)+d);
