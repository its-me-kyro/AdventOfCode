// 2017 Day 5 Part 2: A Maze of Twisty Trampolines, All Alike
// Original story: https://adventofcode.com/2017/day/5
// Problem: Decrement offsets at least three instead.
// Approach: Apply conditional update before each jump.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const raw = require('fs').readFileSync('input.txt', 'utf8').trim();
const offsets = raw ? raw.split(/\s+/).map(Number) : [];
let pos = 0, steps = 0;
while (pos >= 0 && pos < offsets.length) {
  const offset = offsets[pos];
  offsets[pos] += PART === 2 && offset >= 3 ? -1 : 1;
  pos += offset;
  steps++;
}
console.log(steps);
