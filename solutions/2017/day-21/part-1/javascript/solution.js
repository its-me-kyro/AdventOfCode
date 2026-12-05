// 2017 Day 21 Part 1: Fractal Art
// Original story: https://adventofcode.com/2017/day/21
// Problem: Count lit pixels after five enhancement rounds.
// Approach: Index rules by rotations/reflections, split grid into 2 or 3 blocks and stitch outputs.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs');
const PART = 1;
const args=process.argv.slice(2);
const steps=args.length===0?(PART===1?5:18):(args.length===2&&args[0]==='--steps'?Number(args[1]):-1);
if(!Number.isSafeInteger(steps)||steps<0)throw new Error('invalid steps');
const rules=new Map();
function rotate(g){return g.map((_,i)=>g.map(row=>row[i]).reverse().join(''));}
for(const line of fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/).filter(Boolean)){
  const [a,b]=line.split('=>').map(s=>s.trim());let g=a.split('/');
  for(let i=0;i<4;i++){
    for(const key of [g.join('/'),g.map(s=>[...s].reverse().join('')).join('/')]){
      if(rules.has(key)&&rules.get(key).join('/')!==b)throw new Error('inconsistent rules');
      rules.set(key,b.split('/'));
    }
    g=rotate(g);
  }
}
let g=['.#.','..#','###'];
for(let step=0;step<steps;step++){
  const d=g.length%2===0?2:3,next=[];
  for(let y=0;y<g.length;y+=d){
    const rows=Array(d+1).fill('');
    for(let x=0;x<g.length;x+=d){
      const tile=rules.get(g.slice(y,y+d).map(row=>row.slice(x,x+d)).join('/'));
      if(!tile)throw new Error('missing rule');
      for(let r=0;r<=d;r++)rows[r]+=tile[r];
    }
    next.push(...rows);
  }
  g=next;
}
console.log(g.reduce((a,s)=>a+(s.match(/#/g)||[]).length,0));
