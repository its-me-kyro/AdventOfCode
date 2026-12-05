// 2023 Day 22 Part 1: Sand Slabs
// Original story: https://adventofcode.com/2023/day/22
// Problem: Count bricks safely removable after settling.
// Approach: Sort by bottom z, drop to highest overlapping support, build support graph.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('fs');
const PART=1;
const bricks=fs.readFileSync('input.txt','utf8').split(/\r?\n/).filter(r=>r.trim()).map(row=>{
 const ends=row.split('~').map(s=>s.split(',').map(x=>{if(!/^-?\d+$/.test(x.trim()))throw Error('invalid integer');return BigInt(x.trim());}));
 if(ends.length!==2||ends.some(a=>a.length!==3))throw Error('invalid brick');
 const [a,b]=ends,lo=a.map((x,i)=>x<b[i]?x:b[i]),hi=a.map((x,i)=>x>b[i]?x:b[i]);
 if(lo[2]<1n||lo.filter((x,i)=>x!==hi[i]).length>1)throw Error('invalid brick');
 return [...lo,...hi];
});
bricks.sort((a,b)=>a[2]<b[2]?-1:a[2]>b[2]?1:0);
const laid=[],supports=[],supported=bricks.map(()=>[]);
for(const [i,[x1,y1,z1,x2,y2,z2]] of bricks.entries()){
 let floor=0n,touch=[];
 for(const [j,[a,b,c,d,top]] of laid.entries())if(x1<=c&&a<=x2&&y1<=d&&b<=y2){
  if(top>floor){floor=top;touch=[];}
  if(top===floor)touch.push(j);
 }
 if(floor>=z1)throw Error('overlapping input bricks');
 laid.push([x1,y1,x2,y2,floor+1n+z2-z1]);supports.push(touch.length);
 for(const j of touch)supported[j].push(i);
}
if(PART===1)console.log(supported.filter(kids=>kids.every(k=>supports[k]>1)).length);
else{
 let total=0n;
 for(let i=0;i<bricks.length;i++){
  const left=supports.slice(),fallen=[i];
  for(const j of fallen)for(const k of supported[j])if(--left[k]===0)fallen.push(k);
  total+=BigInt(fallen.length-1);
 }
 console.log(String(total));
}
