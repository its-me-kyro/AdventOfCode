// 2017 Day 6 Part 2: Memory Reallocation
// Original story: https://adventofcode.com/2017/day/6
// Problem: Find loop length.
// Approach: Store first step for each state and subtract on repeat.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const raw = require('fs').readFileSync('input.txt', 'utf8').trim();
let banks = raw ? raw.split(/\s+/).map(BigInt) : [];
if (!banks.length || banks.some(x => x < 0n)) throw new Error('Expected nonnegative banks');
const seen = new Map();
const n = banks.length;
let step = 0;
for (;;) {
  const key = banks.join(',');
  if (seen.has(key)) {
    console.log(PART === 1 ? step : step - seen.get(key));
    break;
  }
  seen.set(key, step++);
  let i = 0;
  for (let j = 1; j < n; ++j) if (banks[j] > banks[i]) i = j;
  const blocks = banks[i], q = blocks / BigInt(n), r = Number(blocks % BigInt(n));
  banks[i] = 0n;
  banks = banks.map(b => b + q);
  for (let j = 1; j <= r; ++j) banks[(i + j) % n]++;
}
