// 2018 Day 11 Part 1: Chronal Charge
// Original story: https://adventofcode.com/2018/day/11
// Problem: Find 3x3 square with greatest power.
// Approach: Compute cell power and summed-area table, scan squares.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('node:fs');
const PART = 1;
const serial = Number(fs.readFileSync('input.txt','utf8').trim()), n=300;
const sat=Array.from({length:n+1},()=>new Int32Array(n+1));
for(let y=1;y<=n;++y){
  let row=0;
  for(let x=1;x<=n;++x){
    const rack=x+10, h=Math.floor((rack*y+serial)*rack/100);
    row+=((h%10)+10)%10-5;
    sat[y][x]=sat[y-1][x]+row;
  }
}
let score=-Infinity, best;
for(let s=PART===1?3:1;s<=(PART===1?3:n);++s)
  for(let y=0;y+s<=n;++y) {
    const top=sat[y], bottom=sat[y+s];
    for(let x=0;x+s<=n;++x) {
      const v=bottom[x+s]-bottom[x]-top[x+s]+top[x];
      if(v>score) { score=v; best=[x+1,y+1,s]; }
    }
  }
console.log((PART===1?best.slice(0,2):best).join(','));
