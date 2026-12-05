// 2026 Day 2 Part 1: Fulminating Farmland
// Original story: https://adventofcode.com/2026/day/2
// Problem: Compute robot travel along repeating roygbv waypoints.
// Approach: Map each color to index and sum (next-current+6)%6 or 6, starting at red.
// Provenance: Corrected from uploaded static archive
// Version: 26.5.1

const fs = require('node:fs');
const colors = 'roygbv';
let pos = 0, distance = 0;
for (const color of fs.readFileSync('input.txt','utf8').trim()) {
  const next = colors.indexOf(color);
  if (next < 0) throw new Error(`Unknown color ${color}`);
  distance += (next - pos + 6) % 6 || 6;
  pos = next;
}
console.log(distance);
