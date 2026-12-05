// 2018 Day 7 Part 2: The Sum of Its Parts
// Original story: https://adventofcode.com/2018/day/7
// Problem: Find completion time with multiple workers and letter-based durations.
// Approach: Simulate completion events, releasing dependencies and assigning ready tasks.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const PART = 2;
const text = fs.readFileSync('input.txt', 'utf8');
let workers = 5, base = 60;
for (let i=2; i<process.argv.length; i+=2) {
  const key=process.argv[i], value=Number(process.argv[i+1]);
  if (!Number.isSafeInteger(value)) throw new Error('Invalid option value');
  if (key==='--workers') workers=value;
  else if (key==='--base') base=value;
  else throw new Error('Unknown option ' + key);
}
if (workers<1 || base<0) throw new Error('Invalid scheduling parameters');
const needs = new Map();
for (const [,a,b] of text.matchAll(/Step ([A-Z]) must be finished before step ([A-Z]) can begin\./g)) {
  if (!needs.has(a)) needs.set(a,new Set());
  if (!needs.has(b)) needs.set(b,new Set());
  needs.get(b).add(a);
}
const done=new Set(), active=new Map(), order=[];
let time=0;
while (done.size<needs.size) {
  const ready=[...needs.keys()].filter(t=>!done.has(t) && !active.has(t) &&
                [...needs.get(t)].every(dep=>done.has(dep))).sort();
  if (PART===1) {
    if (!ready.length) throw new Error('Dependency cycle');
    done.add(ready[0]);order.push(ready[0]);
    continue;
  }
  for (const t of ready.slice(0,workers-active.size)) active.set(t,time+base+t.charCodeAt(0)-64);
  if (!active.size) throw new Error('Dependency cycle');
  time=Math.min(...active.values());
  for (const [t,end] of active) if (end===time) { done.add(t); active.delete(t); }
}
console.log(PART===1 ? order.join('') : time);
