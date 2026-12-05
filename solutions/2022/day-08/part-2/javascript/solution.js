// 2022 Day 8 Part 2: Treetop Tree House
// Original story: https://adventofcode.com/2022/day/8
// Problem: Find maximum scenic score.
// Approach: Compute viewing distance in each direction to first equal-or-higher tree; multiply.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART=2;
const fs=require('node:fs');
const g=fs.readFileSync('input.txt','utf8').trim().split(/\s+/);
const h=g.length,w=g[0].length;
if(!w || g.some(row=>row.length!==w || /[^0-9]/.test(row))) throw Error('Expected rectangular digit grid');
const scores=g.map(()=>Array(w).fill(1)),visible=g.map(()=>Array(w).fill(false));
function scan(len,coord){
  const stack=[];
  for(let i=0;i<len;++i){
    const [x,y]=coord(i),height=g[y][x];
    while(stack.length&&stack.at(-1)[1]<height) stack.pop();
    if(stack.length) scores[y][x]*=i-stack.at(-1)[0];
    else {visible[y][x]=true;scores[y][x]*=i;}
    stack.push([i,height]);
  }
}
for(let y=0;y<h;++y){scan(w,i=>[i,y]);scan(w,i=>[w-1-i,y]);}
for(let x=0;x<w;++x){scan(h,i=>[x,i]);scan(h,i=>[x,h-1-i]);}
let count=0,best=0;
for(let y=0;y<h;++y)for(let x=0;x<w;++x){count+=visible[y][x];best=Math.max(best,scores[y][x]);}
console.log(PART===1?count:best);
