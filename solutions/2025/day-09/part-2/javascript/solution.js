// 2025 Day 9 Part 2: Movie Theater
// Original story: https://adventofcode.com/2025/day/9
// Problem: Require rectangle filled by red/green polygon tiles.
// Approach: Coordinate-compress polygon boundaries and mark interior/exterior; test each candidate rectangle for no exterior cells with prefix sums.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("fs");
const PART = 2;
const text = fs.readFileSync("input.txt", "utf8").replace(/\r/g, "");
const p=text.trim().split('\n').filter(Boolean).map(s=>s.split(',').map(Number));const area=(a,b)=>BigInt(Math.abs(a[0]-b[0])+1)*BigInt(Math.abs(a[1]-b[1])+1);let best=0n;
if(PART===1){for(let i=0;i<p.length;i++)for(let j=i+1;j<p.length;j++){let a=area(p[i],p[j]);if(a>best)best=a;}}
else{function axis(k){let v=p.map(a=>a[k]);return [...new Set([...v,...v.map(x=>x+1),Math.min(...v)-1,Math.max(...v)+2])].sort((a,b)=>a-b);}const xs=axis(0),ys=axis(1),xi=new Map(xs.map((v,i)=>[v,i])),yi=new Map(ys.map((v,i)=>[v,i])),w=xs.length-1,h=ys.length-1,g=new Uint8Array(w*h);
for(let i=0;i<p.length;i++){let [a,b]=p[i],[c,d]=p[(i+1)%p.length];let l=xi.get(Math.min(a,c)),r=xi.get(Math.max(a,c)+1),t=yi.get(Math.min(b,d)),u=yi.get(Math.max(b,d)+1);for(let y=t;y<u;y++)g.fill(1,y*w+l,y*w+r);}
let q=new Int32Array(w*h),head=0,tail=1;g[0]=2;function visit(i){if(!g[i]){g[i]=2;q[tail++]=i;}}while(head<tail){let i=q[head++],x=i%w,y=Math.floor(i/w);if(x)visit(i-1);if(x+1<w)visit(i+1);if(y)visit(i-w);if(y+1<h)visit(i+w);}
let stride=w+1,pref=new Int32Array((w+1)*(h+1));for(let y=0;y<h;y++){let run=0;for(let x=0;x<w;x++){run+=g[y*w+x]===2?1:0;pref[(y+1)*stride+x+1]=pref[y*stride+x+1]+run;}}
for(let i=0;i<p.length;i++)for(let j=i+1;j<p.length;j++){let a=p[i],b=p[j],v=area(a,b);if(v<=best)continue;let l=xi.get(Math.min(a[0],b[0])),r=xi.get(Math.max(a[0],b[0])+1),t=yi.get(Math.min(a[1],b[1])),u=yi.get(Math.max(a[1],b[1])+1);if(pref[u*stride+r]-pref[u*stride+l]-pref[t*stride+r]+pref[t*stride+l]===0)best=v;}}
console.log(best.toString());
