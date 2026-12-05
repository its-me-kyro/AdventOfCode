// 2021 Day 12 Part 1: Passage Pathing
// Original story: https://adventofcode.com/2021/day/12
// Problem: Count start-to-end paths visiting small caves at most once.
// Approach: DFS with small-cave visited mask; memoize states if graph has finite paths.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('node:fs');
const part=1;
const caves=new Map();
for(const row of fs.readFileSync('input.txt','utf8').split(/\r?\n/)){
    if(!row.trim())continue;
    const [a,b,...extra]=row.trim().split('-');
    if(!a||!b||extra.length)throw Error('Malformed cave edge');
    if(!caves.has(a))caves.set(a,new Set());
    if(!caves.has(b))caves.set(b,new Set());
    caves.get(a).add(b);caves.get(b).add(a);
}
if(!caves.has('start')||!caves.has('end')){console.log(0);process.exit(0);}
const small=new Map();
let offset=0n;
for(const x of caves.keys())if(/^[a-z]+$/.test(x))small.set(x,1n<<offset++);
const initial=['start',small.get('start'),part===1];
const key=([n,m,u])=>n+'|'+m.toString()+'|'+Number(u);
const nodes=[initial], ids=new Map([[key(initial),0]]);
const edges=[], reverse=[[]], ends=[];
for(let i=0;i<nodes.length;i++){
    const [n,mask,used]=nodes[i];
    edges.push([]);
    if(n==='end'){ends.push(i);continue;}
    for(const dest of caves.get(n)){
        if(dest==='start')continue;
        const bit=small.get(dest)||0n, repeated=(mask&bit)!==0n;
        if(repeated&&used)continue;
        const next=[dest,mask|bit,used||repeated], k=key(next);
        if(!ids.has(k)){ids.set(k,nodes.length);nodes.push(next);reverse.push([]);}
        const j=ids.get(k);
        edges[i].push(j);reverse[j].push(i);
    }
}
const live=new Set(ends), scan=[...ends];
for(let j=0;j<scan.length;j++)for(const p of reverse[scan[j]])
    if(!live.has(p)){live.add(p);scan.push(p);}
if(!live.has(0)){console.log(0);process.exit(0);}
const waits=edges.map(e=>e.filter(j=>live.has(j)).length), counts=nodes.map(()=>0n);
const queue=[...ends];
for(const i of ends)counts[i]=1n;
for(let p=0;p<queue.length;p++){
    const j=queue[p];
    for(const i of reverse[j])if(live.has(i)){
        counts[i]+=counts[j];
        if(--waits[i]===0)queue.push(i);
    }
}
console.log(queue.length===live.size?counts[0].toString():'infinite');
