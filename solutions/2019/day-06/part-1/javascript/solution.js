// 2019 Day 6 Part 1: Universal Orbit Map
// Original story: https://adventofcode.com/2019/day/6
// Problem: Count direct and indirect orbits.
// Approach: Build child-to-parent map and memoize depth from COM.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const TRANSFER=false;


const fs=require("node:fs"), parent=new Map(), edges=new Map();
function neighbor(a,b) {
    if(!edges.has(a)) edges.set(a,[]);
    edges.get(a).push(b);
}
for(const raw of fs.readFileSync("input.txt","utf8").split(/\r?\n/)){
    if(!raw.trim()) continue;
    const parts=raw.trim().split(")"),[a,b]=parts;
    if(parts.length!==2||!a||!b||a===b||b==="COM"||parent.has(b)) throw Error("invalid orbit link");
    parent.set(b,a);neighbor(a,b);neighbor(b,a);
}
function distances(start) {
    const q=[start],dist=new Map([[start,0]]);
    for(let i=0;i<q.length;++i) for(const b of edges.get(q[i])??[]) {
        if(!dist.has(b)) {dist.set(b,dist.get(q[i])+1);q.push(b);}
    }
    return dist;
}
const dist=distances("COM");
if(dist.size!==parent.size+1) throw Error("orbits not connected to COM");
if(!TRANSFER) console.log([...dist.values()].reduce((a,b)=>a+b,0));
else {
    if(!parent.has("YOU")||!parent.has("SAN")) throw Error("missing YOU or SAN");
    console.log(distances(parent.get("YOU")).get(parent.get("SAN")));
}
