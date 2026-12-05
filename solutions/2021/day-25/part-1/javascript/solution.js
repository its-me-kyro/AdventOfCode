// 2021 Day 25 Part 1: Sea Cucumber
// Original story: https://adventofcode.com/2021/day/25
// Problem: Find first step with no movement.
// Approach: Simulate east moves synchronously then south moves, wrapping boundaries.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('fs');
let g=fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/).map(s=>[...s]);
const h=g.length,w=g[0].length;
if(!w||g.some(r=>r.length!==w||r.some(c=>!'.>v'.includes(c))))throw Error('bad grid');
for(let step=1;;step++){
 let moved=false;
 for(const species of ['>','v']){
  const t=g.map(r=>r.slice());
  for(let y=0;y<h;y++) for(let x=0;x<w;x++) if(g[y][x]===species){
   const a=(y+(species==='v'?1:0))%h,b=(x+(species==='>'?1:0))%w;
   if(g[a][b]==='.'){t[y][x]='.';t[a][b]=species;moved=true;}
  }
  g=t;
 }
 if(!moved){console.log(step);break;}
}
