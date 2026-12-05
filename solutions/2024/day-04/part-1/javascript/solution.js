// 2024 Day 4 Part 1: Ceres Search
// Original story: https://adventofcode.com/2024/day/4
// Problem: Count XMAS occurrences in eight grid directions.
// Approach: For each starting cell check four letters along each direction within bounds.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const g=require('node:fs').readFileSync('input.txt','utf8').trim().split(/\r?\n/);
const h=g.length,w=g[0].length;
let answer=0;
for(let y=0;y<h;y++)for(let x=0;x<w;x++){
  if(PART===1&&g[y][x]==='X')for(let dy=-1;dy<=1;dy++)for(let dx=-1;dx<=1;dx++){
    if((dy||dx)&&[...'XMAS'].every((c,i)=>g[y+i*dy]?.[x+i*dx]===c))answer++;
  }
  if(PART===2&&x>0&&x+1<w&&y>0&&y+1<h&&g[y][x]==='A'){
    const valid=(a,b)=>(a==='M'&&b==='S')||(a==='S'&&b==='M');
    if(valid(g[y-1][x-1],g[y+1][x+1])&&valid(g[y-1][x+1],g[y+1][x-1]))answer++;
  }
}
console.log(answer);
