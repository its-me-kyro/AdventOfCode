// 2018 Day 10 Part 2: The Stars Align
// Original story: https://adventofcode.com/2018/day/10
// Problem: Report time of alignment.
// Approach: Return time associated with readable minimum.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs'), PART=2;
const FONT = {};
const pattern=/^position=<\s*(-?\d+)\s*,\s*(-?\d+)\s*>\s*velocity=<\s*(-?\d+)\s*,\s*(-?\d+)\s*>$/;
const points=fs.readFileSync('input.txt','utf8').split(/\r?\n/).filter(s=>s.trim()).map(row=>{
  const m=pattern.exec(row.trim());
  if(!m) throw Error('invalid position/velocity record');
  return m.slice(1).map(BigInt);
});
if(!points.length) throw Error('no lights');
const cmp=(a,b)=>a<b?-1:a>b?1:0;
const floor=(a,b)=>a/b-(a%b<0n?1n:0n);
function upper(lines){
  const best=new Map();
  for(const [m,b] of lines) if(!best.has(m)||b>best.get(m)) best.set(m,b);
  const starts=[], hull=[];
  for(const [m,b] of [...best].sort((a,b)=>cmp(a[0],b[0]))){
    let start;
    while(hull.length){
      const [pm,pb]=hull.at(-1);
      start=-floor(b-pb,m-pm);
      if(hull.length===1||start>starts.at(-1)) break;
      hull.pop();starts.pop();
    }
    if(hull.length) starts.push(start);
    hull.push([m,b]);
  }
  return {starts,hull,i:0};
}
const env=[upper(points.map(([x,y,sx])=>[sx,x])),
           upper(points.map(([x,y,sx])=>[-sx,-x])),
           upper(points.map(([x,y,sx,sy])=>[sy,y])),
           upper(points.map(([x,y,sx,sy])=>[-sy,-y]))];
const cuts=[...new Set([0n,...env.flatMap(e=>e.starts.filter(t=>t>0n))])].sort(cmp);
let best, moment=0n;
cuts.forEach((lo,i)=>{
  const [[a,b],[c,d],[e,f],[g,h]]=env.map(w=>{
    while(w.i<w.starts.length&&w.starts[w.i]<=lo) ++w.i;
    return w.hull[w.i];
  });
  const ax=a+c, bx=b+d+1n, ay=e+g, by=f+h+1n, times=[lo];
  if(i+1<cuts.length){
    const hi=cuts[i+1]-1n;
    times.push(hi);
    const A=ax*ay;
    if(A>0n){
      const v=floor(-(ax*by+ay*bx),2n*A);
      for(const t of [v,v+1n]) times.push(t<lo?lo:t>hi?hi:t);
    }
  }
  for(const t of times){
    const area=(ax*t+bx)*(ay*t+by);
    if(best===undefined||area<best||(area===best&&t<moment)){best=area;moment=t;}
  }
});
if(PART===2){console.log(moment.toString());process.exit(0);}
if(best>1_000_000n) throw Error('render too large');
const lights=points.map(([x,y,sx,sy])=>[x+moment*sx,y+moment*sy]);
const cols=lights.map(p=>p[0]).sort(cmp), rowIds=lights.map(p=>p[1]).sort(cmp);
const x0=cols[0],y0=rowIds[0],w=Number(cols.at(-1)-x0+1n),h=Number(rowIds.at(-1)-y0+1n);
const grid=Array.from({length:h},()=>Array(w).fill('.'));
for(const [x,y] of lights) grid[Number(y-y0)][Number(x-x0)]='#';
if(process.argv.includes('--raster')) console.log(grid.map(r=>r.join('')).join('\n'));
else {
  const map=new Map(Object.entries(FONT).map(([k,v])=>[v,k[0]]));
  const filled=Array.from({length:w},(_,x)=>grid.some(r=>r[x]==='#'));
  let text='';
  for(let a=0;a<w;){
    if(!filled[a]){++a;continue;}
    let b=a+1;
    while(b<w&&filled[b]) ++b;
    const glyph=grid.map(row=>row.slice(a,b).join('')).join('/');
    if(!map.has(glyph)) throw Error('unknown glyph; use --raster to inspect the exact display');
    text+=map.get(glyph);a=b;
  }
  console.log(text);
}
