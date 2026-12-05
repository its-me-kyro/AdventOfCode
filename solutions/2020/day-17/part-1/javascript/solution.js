// 2020 Day 17 Part 1: Conway Cubes
// Original story: https://adventofcode.com/2020/day/17
// Problem: Count active cells after six 3D cycles.
// Approach: Count sparse neighbor frequencies and apply survival/birth rules.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const dim=PART===1?3:4,ds=[];function offsets(a=[]){if(a.length===dim){if(a.some(Boolean))ds.push(a);return;}for(let i=-1;i<=1;i++)offsets([...a,i]);}offsets();let active=new Set();text.split(/\r?\n/).forEach((r,y)=>[...r].forEach((c,x)=>{if(c==='#')active.add([x,y,...Array(dim-2).fill(0)].join(','));}));for(let t=0;t<6;t++){const counts=new Map();for(const key of active){const a=key.split(',').map(Number);for(const d of ds){const k=a.map((x,i)=>x+d[i]).join(',');counts.set(k,(counts.get(k)||0)+1);}}active=new Set([...counts].filter(([k,n])=>n===3||n===2&&active.has(k)).map(([k])=>k));}console.log(active.size);
