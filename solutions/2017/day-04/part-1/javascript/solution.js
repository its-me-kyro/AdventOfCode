// 2017 Day 4 Part 1: High-Entropy Passphrases
// Original story: https://adventofcode.com/2017/day/4
// Problem: Count passphrases with no duplicate words.
// Approach: Compare list length to set size.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const lines = require('fs').readFileSync('input.txt', 'utf8').split(/\r?\n/);
let valid = 0;
for (const line of lines) {
  const phrase = line.trim();
  if (!phrase) continue;
  const keys = phrase.split(/\s+/).map(w => PART === 1 ? w : [...w].sort().join(''));
  if (keys.length === new Set(keys).size) valid++;
}
console.log(valid);
