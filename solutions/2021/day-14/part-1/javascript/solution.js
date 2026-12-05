// 2021 Day 14 Part 1: Extended Polymerization
// Original story: https://adventofcode.com/2021/day/14
// Problem: Find element frequency spread after ten steps.
// Approach: Count adjacent pairs and expand each pair into two; count inserted elements.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs');
const part=1;
const lines=fs.readFileSync('input.txt','utf8').split(/\r?\n/).map(s=>s.trim()).filter(Boolean);
const polymer=lines.shift();
if(!/^[A-Z]+$/.test(polymer||''))throw Error('Expected a polymer template');
const rules=new Map();
for(const line of lines){
    const m=/^([A-Z]{2})\s*->\s*([A-Z])$/.exec(line);
    if(!m||(rules.has(m[1])&&rules.get(m[1])!==m[2]))throw Error('Invalid or conflicting insertion rule');
    rules.set(m[1],m[2]);
}
const add=(map,key,n)=>map.set(key,(map.get(key)||0n)+n);
let pairs=new Map();
const chars=new Map();
for(let i=0;i<polymer.length;i++){
    add(chars,polymer[i],1n);
    if(i)add(pairs,polymer.slice(i-1,i+1),1n);
}
for(let i=0;i<(part===1?10:40);i++){
    const next=new Map();
    for(const [pair,n] of pairs){
        if(!rules.has(pair)){add(next,pair,n);continue;}
        const c=rules.get(pair);
        add(chars,c,n);add(next,pair[0]+c,n);add(next,c+pair[1],n);
    }
    pairs=next;
}
const v=[...chars.values()].sort((a,b)=>a<b?-1:a>b?1:0);
console.log((v[v.length-1]-v[0]).toString());
