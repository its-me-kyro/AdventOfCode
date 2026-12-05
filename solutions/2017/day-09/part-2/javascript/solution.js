// 2017 Day 9 Part 2: Stream Processing
// Original story: https://adventofcode.com/2017/day/9
// Problem: Count uncanceled garbage characters.
// Approach: Increment count only inside garbage excluding terminators and canceled characters.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
let depth = 0, score = 0, count = 0, garbage = false, cancel = false;
const input = require('fs').readFileSync('input.txt', 'utf8').replace(/[\r\n]+$/, '');
for (const c of input) {
  if (cancel) cancel = false;
  else if (garbage) {
    if (c === '!') cancel = true;
    else if (c === '>') garbage = false;
    else count++;
  } else if (c === '<') garbage = true;
  else if (c === '{') score += ++depth;
  else if (c === '}') depth--;
}
console.log(PART === 1 ? score : count);
