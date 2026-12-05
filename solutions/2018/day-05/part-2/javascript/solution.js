// 2018 Day 5 Part 2: Alchemical Reduction
// Original story: https://adventofcode.com/2018/day/5
// Problem: Find shortest after removing one unit type.
// Approach: Filter each letter case-insensitively and rerun stack.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const PART = 2;
const text = fs.readFileSync('input.txt', 'utf8');
const polymer = text.trim();
function remaining(omit = 0) {
  const stack = [];
  for (let i = 0; i < polymer.length; ++i) {
    const unit = polymer.charCodeAt(i);
    if ((unit | 32) === omit) continue;
    if (stack.length && (stack[stack.length - 1] ^ unit) === 32) stack.pop();
    else stack.push(unit);
  }
  return stack.length;
}
let answer = remaining();
if (PART === 2) {
  for (let letter = 97; letter <= 122; ++letter) answer = Math.min(answer, remaining(letter));
}
console.log(answer);
