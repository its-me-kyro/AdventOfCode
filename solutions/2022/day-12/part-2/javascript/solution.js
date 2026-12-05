// 2022 Day 12 Part 2: Hill Climbing Algorithm
// Original story: https://adventofcode.com/2022/day/12
// Problem: Find shortest from any lowest-height cell.
// Approach: Reverse BFS from E with reversed elevation constraint and minimize distance over height a.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('fs'), part = 2;
const rows = fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/);
const h=rows.length,w=rows[0].length;
if (!w || rows.some(r=>r.length!==w)) throw Error('expected rectangular map');
let start=-1,end=-1;
const heights=rows.flatMap((r,y)=>[...r].map((c,x)=>{
    if(c==='S'){start=y*w+x;return 0;}
    if(c==='E'){end=y*w+x;return 25;}
    return c.charCodeAt(0)-97;
}));
if(start<0 || end<0)throw Error('missing endpoint');
const dist=Array(w*h).fill(-1), q=[end];
dist[end]=0;
for(let i=0;i<q.length;i++){
    const n=q[i],x=n%w,y=Math.floor(n/w);
    for(const [u,v] of [[x+1,y],[x-1,y],[x,y+1],[x,y-1]]){
        if(u<0 || v<0 || u>=w || v>=h) continue;
        const m=v*w+u;
        if(dist[m]===-1 && heights[m]+1>=heights[n]) {dist[m]=dist[n]+1;q.push(m);}
    }
}
let best=Infinity;
for(let i=0;i<dist.length;i++) if(heights[i]===0 && dist[i]>=0) best=Math.min(best,dist[i]);
console.log(part===1 ? dist[start] : Number.isFinite(best) ? best : -1);
