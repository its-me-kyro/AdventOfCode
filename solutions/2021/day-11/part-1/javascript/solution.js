// 2021 Day 11 Part 1: Dumbo Octopus
// Original story: https://adventofcode.com/2021/day/11
// Problem: Count flashes in 100 steps.
// Approach: Increment all, queue cells above nine, propagate once per cell then reset flashed cells.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('node:fs');
const part = 1;
const rows = fs.readFileSync('input.txt','utf8').split(/\r?\n/).map(x=>x.trim()).filter(Boolean);
if (!rows.length || !rows.every(r => r.length===rows[0].length && /^[0-9]+$/.test(r)))
    throw Error('Expected a nonempty rectangular digit grid');
const h=rows.length,w=rows[0].length;
const grid=Array.from(rows.join(''),Number), neighbors=[];
for(let y=0;y<h;y++)for(let x=0;x<w;x++){
    const near=[];
    for(let yy=Math.max(0,y-1);yy<Math.min(h,y+2);yy++)
        for(let xx=Math.max(0,x-1);xx<Math.min(w,x+2);xx++)
            if(yy!==y || xx!==x) near.push(yy*w+xx);
    neighbors.push(near);
}
const seen = new Set();
let total=0;
for(let step=1;part===2 || step<=100;step++){
    if(part===2){
        const state=grid.join('');
        if(seen.has(state)){console.log(-1);process.exit(0);}
        seen.add(state);
    }
    const queue=[];
    for(let i=0;i<grid.length;i++)if(++grid[i]===10)queue.push(i);
    for(let p=0;p<queue.length;p++)
        for(const j of neighbors[queue[p]])if(++grid[j]===10)queue.push(j);
    for(const i of queue) grid[i]=0;
    total+=queue.length;
    if(part===2&&queue.length===grid.length){console.log(step);process.exit(0);}
}
console.log(total);
