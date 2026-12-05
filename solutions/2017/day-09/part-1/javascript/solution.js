// 2017 Day 9 Part 1: Stream Processing
// Original story: https://adventofcode.com/2017/day/9
// Problem: Calculate nested group score.
// Approach: Scan characters with garbage and cancellation state, add depth at group opens.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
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
