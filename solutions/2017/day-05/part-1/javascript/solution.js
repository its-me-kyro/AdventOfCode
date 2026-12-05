// 2017 Day 5 Part 1: A Maze of Twisty Trampolines, All Alike
// Original story: https://adventofcode.com/2017/day/5
// Problem: Count jumps before exiting offset array.
// Approach: Read offset, increment its cell, then jump by old value.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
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
