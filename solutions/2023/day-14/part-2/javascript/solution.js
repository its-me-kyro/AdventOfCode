// 2023 Day 14 Part 2: Parabolic Reflector Dish
// Original story: https://adventofcode.com/2023/day/14
// Problem: Find load after billion spin cycles.
// Approach: Simulate N/W/S/E tilts, detect repeated grid and skip periods.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const PART=2;
const g=require('node:fs').readFileSync('input.txt','utf8').trimEnd().split(/\r?\n/).map(x=>Array.from(x));
const h=g.length,w=g[0].length;
function tilt(vertical,rev){
  const lines=vertical?w:h,span=vertical?h:w,step=rev?-1:1,first=rev?span-1:0;
  for(let line=0;line<lines;line++){
    let store=first;
    for(let pos=first;pos>=0&&pos<span;pos+=step){
      const y=vertical?pos:line,x=vertical?line:pos;
      const c=g[y][x];
      if(c==='#')store=pos+step;
      else if(c==='O'){
        if(pos!==store){
          g[y][x]='.';
          g[vertical?store:line][vertical?line:store]='O';
        }
        store+=step;
      }
    }
  }
}
if(PART===1)tilt(true,false);
else{
  const limit=1000000000,states=new Map();
  for(let i=0;i<limit;){
    const key=g.map(row=>row.join('')).join('\n');
    if(states.has(key)){
      const period=i-states.get(key),skip=Math.floor((limit-i)/period);
      if(skip){i+=skip*period;continue;}
    }else states.set(key,i);
    tilt(true,false);tilt(false,false);tilt(true,true);tilt(false,true);i++;
  }
}
let result=0;
g.forEach((row,y)=>{for(const c of row) if(c==='O')result+=h-y;});
console.log(result);
