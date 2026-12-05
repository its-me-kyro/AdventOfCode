// 2026 Day 4 Part 2: Perilous Pier
// Original story: https://adventofcode.com/2026/day/4
// Problem: Find shortest pattern compatible with concatenated barcodes.
// Approach: Join lines then apply same residue test; accelerate by marking all conflicting index distances and rejecting their divisors.
// Provenance: Corrected from uploaded static archive
// Version: 26.5.1

const fs = require('node:fs');
const s = fs.readFileSync('input.txt','utf8').replace(/\s/g,'');
// All known characters at indices congruent modulo k must agree.
// A difference d between conflicting colors forbids every divisor of d.
// Bitsets detect all conflicting distances, including non-adjacent repeats.
const masks = new Map();
let known = 0n;
for (let i = 0; i < s.length; i++) {
  if (s[i] === '?') continue;
  const bit = 1n << BigInt(i);
  known |= bit;
  masks.set(s[i], (masks.get(s[i]) || 0n) | bit);
}
const forbidden = new Uint8Array(s.length + 1);
for (let d = 1; d < s.length; d++) {
  const shift = BigInt(d);
  if ([...masks.values()].some(mask => ((mask >> shift) & (known ^ mask)) !== 0n)) {
    for (let k = 1; k * k <= d; k++) if (d % k === 0) {
      forbidden[k] = 1;
      forbidden[d / k] = 1;
    }
  }
}
let answer = 0;
if (s.length) for (let k = 1; k <= s.length; k++) if (!forbidden[k]) { answer = k; break; }
console.log(answer);
