// 2022 Day 5 Part 2: Supply Stacks
// Original story: https://adventofcode.com/2022/day/5
// Problem: Move groups without reversing order.
// Approach: Slice top block and extend destination with original order.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART=2;
const fs=require('node:fs');
const lines=fs.readFileSync('input.txt','utf8').split(/\r?\n/);
const sep=lines.findIndex(line=>!line.trim());
if(sep<1) throw Error('Missing stack drawing separator');
const labels=[...lines[sep-1].matchAll(/\d+/g)];
const ids=labels.map(m=>BigInt(m[0]));
if(!ids.length || new Set(ids).size!==ids.length || ids.includes(0n)) throw Error('Invalid stack labels');
const stacks=new Map(ids.map(id=>[id,[]]));
for(let i=sep-2;i>=0;--i){
  const used=new Set();
  for(const m of lines[i].matchAll(/\[([A-Z])\]/g)){
    const offsets=labels.map(l=>Math.abs(2*(m.index+1)-(2*l.index+l[0].length-1)));
    const dist=Math.min(...offsets), id=ids[offsets.indexOf(dist)];
    if(dist>2 || offsets.indexOf(dist)!==offsets.lastIndexOf(dist) || used.has(id)) throw Error('Unaligned crate');
    used.add(id);stacks.get(id).push(m[1]);
  }
}
for(const line of lines.slice(sep+1)){
  if(!line.trim()) continue;
  const m=line.match(/^\s*move (\d+) from (\d+) to (\d+)\s*$/);
  if(!m) throw Error('Invalid move');
  const n=Number(m[1]),src=BigInt(m[2]),dst=BigInt(m[3]);
  if(!stacks.has(src)||!stacks.has(dst)||!Number.isSafeInteger(n)||n>stacks.get(src).length) throw Error('Invalid move');
  if(!n||src===dst) continue;
  const a=stacks.get(src),b=stacks.get(dst),batch=a.splice(a.length-n);
  if(PART===1) batch.reverse();
  for(const c of batch) b.push(c);
}
console.log(ids.map(id=>stacks.get(id).at(-1)??'').join(''));
