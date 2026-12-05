// 2018 Day 4 Part 1: Repose Record
// Original story: https://adventofcode.com/2018/day/4
// Problem: Find sleepiest guard times most slept minute.
// Approach: Sort events and accumulate per-guard minute histograms.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const PART = 1;
const text = fs.readFileSync('input.txt', 'utf8');
const bins = new Map();
let guard, start;
for (const line of text.split(/\r?\n/).filter(s => s.trim()).sort()) {
  const minute = Number(line.slice(15, 17)), event = line.slice(19);
  if (event.startsWith('Guard #')) guard = Number(event.match(/#(\d+)/)[1]);
  else if (event === 'falls asleep') start = minute;
  else if (event === 'wakes up') {
    if (!bins.has(guard)) bins.set(guard, Array(60).fill(0));
    for (let m = start; m < minute; ++m) ++bins.get(guard)[m];
  } else throw new Error('Unrecognized entry: ' + line);
}
let answer = 0, high = -1;
for (const guard of [...bins.keys()].sort((a,b) => a-b)) {
  const hours = bins.get(guard);
  const peak = Math.max(...hours);
  const score = PART === 1 ? hours.reduce((a, b) => a + b, 0) : peak;
  if (score > high) { high = score; answer = guard * hours.indexOf(peak); }
}
console.log(answer);
