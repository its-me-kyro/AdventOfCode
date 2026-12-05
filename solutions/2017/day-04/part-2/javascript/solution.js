// 2017 Day 4 Part 2: High-Entropy Passphrases
// Original story: https://adventofcode.com/2017/day/4
// Problem: Reject anagram duplicates.
// Approach: Canonicalize each word by sorted letters before set comparison.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const lines = require('fs').readFileSync('input.txt', 'utf8').split(/\r?\n/);
let valid = 0;
for (const line of lines) {
  const phrase = line.trim();
  if (!phrase) continue;
  const keys = phrase.split(/\s+/).map(w => PART === 1 ? w : [...w].sort().join(''));
  if (keys.length === new Set(keys).size) valid++;
}
console.log(valid);
