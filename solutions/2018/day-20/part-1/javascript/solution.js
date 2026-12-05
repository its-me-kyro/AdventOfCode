// 2018 Day 20 Part 1: A Regular Map
// Original story: https://adventofcode.com/2018/day/20
// Problem: Find farthest room distance from regex route.
// Approach: Parse branches using stack of start/end position sets, add undirected doors.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text=require('node:fs').readFileSync('input.txt','utf8');
const route=text.trim();
if(!route.startsWith('^')||!route.endsWith('$'))throw Error('missing anchors');
const g=new Map(),group=[],moves={N:[0,-1],S:[0,1],E:[1,0],W:[-1,0]};
const edges=p=>{if(!g.has(p))g.set(p,new Set());return g.get(p)};
let current=new Set(['0,0']);
for(const t of route.slice(1,-1)){
 if(t in moves){const [dx,dy]=moves[t], next=new Set();
  for(const p of current){const [x,y]=p.split(',').map(Number),n=[x+dx,y+dy].join(',');edges(p).add(n);edges(n).add(p);next.add(n);}
  current=next;
 }else if(t==='(')group.push([new Set(current),new Set()]);
 else if(t==='|'){const [start,end]=group.at(-1);for(const p of current)end.add(p);current=new Set(start);}
 else if(t===')'){const [,end]=group.pop();for(const p of current)end.add(p);current=end;}
 else throw Error('invalid token');
}
if(group.length)throw Error('unclosed group');
const q=['0,0'],dist=new Map([['0,0',0]]), a=process.argv.slice(2);
const threshold=a[0]==='--threshold'?Number(a[1]):1000;
let far=0,count=0;
for(let i=0;i<q.length;i++){const p=q[i],d=dist.get(p);far=Math.max(far,d);if(d>=threshold)count++;
 for(const n of edges(p))if(!dist.has(n)){dist.set(n,d+1);q.push(n);}
}
console.log(PART===1?far:count);
