// 2016 Day 11 Part 1: Radioisotope Thermoelectric Generators
// Original story: https://adventofcode.com/2016/day/11
// Problem: Move all generators and chips to top floor safely.
// Approach: BFS or A* on canonical sorted generator/chip floor pairs and elevator position; reject unsafe states.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const PART = 1;
const opts = process.argv.slice(2);
if (opts.length && (opts.length !== 2 || opts[0] !== '--extra-pairs' || !/^\d+$/.test(opts[1]))) throw Error('Use --extra-pairs N');
const extra = opts.length ? Number(opts[1]) : (PART === 1 ? 0 : 2);
function safe(pairs) {
  const occupied = new Set(pairs.map(([g]) => g));
  return pairs.every(([g,m]) => g === m || !occupied.has(m));
}
function canon(pairs) {
  return pairs.sort((a,b) => a[0]-b[0] || a[1]-b[1]);
}
function minimum(initial) {
  const start = canon(initial), key = (floor,pairs) => floor + '|' + pairs.flat().join('');
  const frontier = [[0,start,0]], seen = new Set([key(0,start)]);
  for (let head=0; head<frontier.length; ++head) {
    const [floor,pairs,distance] = frontier[head];
    if (pairs.every(([g,m]) => g===3 && m===3)) return distance;
    const items = [];
    pairs.forEach((p,i) => p.forEach((x,j) => { if (x === floor) items.push([i,j]); }));
    function move(to, a, b) {
      const next = pairs.map(p => p.slice());
      next[a[0]][a[1]]=to;
      if (b) next[b[0]][b[1]]=to;
      if (!safe(next)) return;
      canon(next);
      const id=key(to,next);
      if (!seen.has(id)) {
        seen.add(id);
        frontier.push([to,next,distance+1]);
      }
    }
    for (const to of [floor-1,floor+1]) {
      if (to < 0 || to > 3) continue;
      for (let i=0; i<items.length; ++i) {
        move(to,items[i]);
        for (let j=i+1; j<items.length; ++j) move(to,items[i],items[j]);
      }
    }
  }
  throw Error('No sequence of safe elevator moves exists');
}
const lines = fs.readFileSync('input.txt','utf8').toLowerCase().split(/\r?\n/).filter(l=>l.trim());
if (lines.length !== 4) throw Error('Expected four floor descriptions');
const elements = new Map();
lines.forEach((line,floor) => {
  for (const [,name,kind] of line.matchAll(/([a-z]+)( generator|-compatible microchip)/g)) {
    if (!elements.has(name)) elements.set(name,[-1,-1]);
    const row=elements.get(name), index=Number(kind!==' generator');
    if (row[index] >= 0) throw Error('Repeated item');
    row[index]=floor;
  }
});
const pairs=[...elements.values(),...Array.from({length:extra},()=>[0,0])];
if (pairs.some(p=>p.includes(-1)) || !safe(pairs)) throw Error('Incomplete pairs or unsafe starting state');
console.log(minimum(pairs));
