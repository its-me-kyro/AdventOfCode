// 2018 Day 6 Part 1: Chronal Coordinates
// Original story: https://adventofcode.com/2018/day/6
// Problem: Find largest finite Manhattan Voronoi area.
// Approach: Assign unique nearest point in bounding rectangle; discard owners touching boundary.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const PART = 1;
const text = fs.readFileSync('input.txt', 'utf8');
const points = text.trim().split(/\r?\n/).filter(l => l.trim()).map(l => l.split(',').map(Number));
const xs = points.map(p => p[0]), ys = points.map(p => p[1]);
const x0 = Math.min(...xs), x1 = Math.max(...xs), y0 = Math.min(...ys), y1 = Math.max(...ys);
if (PART === 1) {
  const areas = points.map(() => 0), unlimited = new Set();
  for (let y = y0; y <= y1; ++y) for (let x = x0; x <= x1; ++x) {
    let owner = -1, best = Infinity;
    for (let i = 0; i < points.length; ++i) {
      const d = Math.abs(x-xs[i]) + Math.abs(y-ys[i]);
      if (d < best) { best = d; owner = i; }
      else if (d === best) owner = -1;
    }
    if (owner < 0) continue;
    ++areas[owner];
    if (x === x0 || x === x1 || y === y0 || y === y1) unlimited.add(owner);
  }
  console.log(Math.max(0, ...areas.filter((_, i) => !unlimited.has(i))));
} else {
  let threshold = 10000;
  if (process.argv.length > 2) {
    if (process.argv.length !== 4 || process.argv[2] !== '--threshold') throw new Error('usage: --threshold value');
    threshold = Number(process.argv[3]);
  }
  if (threshold < 1) console.log(0);
  else {
    const margin = Math.floor(threshold / points.length)+1, vertical = [];
    for (let y = y0-margin; y <= y1+margin; ++y) vertical.push(ys.reduce((s,v) => s+Math.abs(y-v),0));
    vertical.sort((a,b)=>a-b);
    let answer = 0n;
    for (let x = x0-margin; x <= x1+margin; ++x) {
      const limit = threshold-xs.reduce((s,v)=>s+Math.abs(x-v),0);
      let low = 0, high = vertical.length;
      while (low < high) {
        const m = Math.floor((low+high)/2);
        if (vertical[m] < limit) low = m+1;
        else high = m;
      }
      answer += BigInt(low);
    }
    console.log(answer.toString());
  }
}
