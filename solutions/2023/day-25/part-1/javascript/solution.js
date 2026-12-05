// 2023 Day 25 Part 1: Snowverload
// Original story: https://adventofcode.com/2023/day/25
// Problem: Find product of component sizes after cutting three edges.
// Approach: Use Stoer-Wagner global min-cut or repeated max-flow; verify cut size three.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

"use strict";
const fs=require("node:fs");
const rows=[], names=new Set();
for(const line of fs.readFileSync("input.txt","utf8").split(/\r?\n/)){
  if(!line.trim())continue;
  const i=line.indexOf(":");if(i<0)throw Error("missing ':'");
  const left=line.slice(0,i).trim(), right=line.slice(i+1).trim().split(/\s+/).filter(Boolean);
  rows.push([left,right]); names.add(left); for(const other of right)names.add(other);
}
const n=names.size;
if(n<2)throw Error("graph needs at least two vertices");
const ids=new Map([...names].sort().map((s,i)=>[s,i])), adj=Array.from({length:n},()=>new Map());
for(const [left,right] of rows)for(const other of right){
  const a=ids.get(left),b=ids.get(other);if(a!==b){adj[a].set(b,1);adj[b].set(a,1);}
}
const alive=new Set(Array.from({length:n},(_,i)=>i)), group=Array(n).fill(1);
const cmp=(a,b)=>a[0]>b[0]||(a[0]===b[0]&&a[1]<b[1]);
function push(h, entry){
  let i=h.length;h.push(entry);
  while(i){const p=Math.floor((i-1)/2);if(!cmp(h[i],h[p]))break;[h[i],h[p]]=[h[p],h[i]];i=p;}
}
function pop(h){
  const out=h[0],tail=h.pop(); if(!h.length)return out;
  h[0]=tail;
  for(let i=0;;){let a=2*i+1,b=a+1,j=i;if(a<h.length&&cmp(h[a],h[j]))j=a;if(b<h.length&&cmp(h[b],h[j]))j=b;
    if(i===j)break;[h[i],h[j]]=[h[j],h[i]];i=j;
  }
  return out;
}
let best=Infinity, product=0;
while(alive.size>1){
  const seen=new Set(),weights=new Map(),heap=[[0,alive.values().next().value]];
  let prev=-1,chosen=-1,cut=0;
  while(seen.size<alive.size){
    if(!heap.length)throw Error("expected a connected graph");
    const [w,i]=pop(heap);
    if(seen.has(i)||w!==(weights.get(i)??0))continue;
    prev=chosen;chosen=i;cut=w;seen.add(i);
    for(const [k,v] of adj[i])if(!seen.has(k)){
      const sum=(weights.get(k)??0)+v;weights.set(k,sum);push(heap,[sum,k]);
    }
  }
  if(cut<best){best=cut;product=group[chosen]*(n-group[chosen]);}
  for(const [k,v] of adj[chosen]){
    if(k!==prev){const sum=(adj[prev].get(k)??0)+v;adj[prev].set(k,sum);adj[k].set(prev,sum);}
    adj[k].delete(chosen);
  }
  adj[chosen].clear();alive.delete(chosen);group[prev]+=group[chosen];
}
if(best!==3)throw Error("expected a global cut of exactly three wires");
console.log(product);
