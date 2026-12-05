// 2024 Day 6 Part 2: Guard Gallivant
// Original story: https://adventofcode.com/2024/day/6
// Problem: Count obstacle placements causing loops.
// Approach: Try visited path cells except start, simulate tracking (position,direction) repeats.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const g=require('node:fs').readFileSync('input.txt','utf8').trim().split(/\r?\n/);
const h=g.length,w=g[0].length,n=h*w,walls=new Set(),visited=new Set();
let start=-1,heading=0;
g.forEach((row,y)=>[...row].forEach((c,x)=>{if(c==='#')walls.add(y*w+x);else if('^>v<'.includes(c)){start=y*w+x;heading='^>v<'.indexOf(c);}}));
const f=new Int32Array(n*4),normal=new Int32Array(n*4),marks=new Int32Array(n*4);
for(let p=0;p<n;p++){
 const y=Math.floor(p/w),x=p%w;
 [y?p-w:-1,x+1<w?p+1:-1,y+1<h?p+w:-1,x?p-1:-1].forEach((q,d)=>{
  f[p*4+d]=q;normal[p*4+d]=q<0?-1:walls.has(q)?p*4+(d+1)%4:q*4+d;
 });
}
function walk(block,run,collect=false){
 let s=start*4+heading;
 while(s>=0&&marks[s]!==run){
  marks[s]=run;const p=Math.floor(s/4);if(collect)visited.add(p);
  s=block>=0&&f[s]===block?p*4+(s+1)%4:normal[s];
 }
 return s>=0;
}
const loop=walk(-1,1,true);
if(PART===1)console.log(visited.size);
else{
 let count=loop?n-walls.size-visited.size:0,run=2;
 for(const b of visited)if(b!==start&&walk(b,run++))count++;
 console.log(count);
}
