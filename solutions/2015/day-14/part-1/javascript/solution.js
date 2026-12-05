// 2015 Day 14 Part 1: Reindeer Olympics
// Original story: https://adventofcode.com/2015/day/14
// Problem: Find maximum distance after 2503 seconds.
// Approach: Compute full fly/rest cycles plus remaining flying seconds.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('node:fs');
const duration = process.argv[2] === '--seconds' ? Number(process.argv[3]) : 2503;
const runners = fs.readFileSync('input.txt', 'utf8').trim().split(/\r?\n/).filter(s => s.trim()).map(line => line.match(/\d+/g).map(Number));
function distance([speed, flight, rest], seconds) {
  const cycle = flight + rest;
  return speed * (Math.floor(seconds / cycle) * flight + Math.min(flight, seconds % cycle));
}
if (false) {
  const points = runners.map(() => 0);
  for (let t = 1; t <= duration; t++) {
    const distances = runners.map(runner => distance(runner, t));
    const lead = Math.max(...distances);
    distances.forEach((amount, i) => { if (amount === lead) points[i]++; });
  }
  console.log(Math.max(...points));
} else {
  console.log(Math.max(...runners.map(runner => distance(runner, duration))));
}
