// 2021 Day 20 Part 1: Trench Map
// Original story: https://adventofcode.com/2021/day/20
// Problem: Count lit pixels after two enhancements.
// Approach: Track finite region plus infinite background bit, use 9-bit lookup and update background.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const STEPS = 1 === 1 ? 2 : 50;
const [algo, image] = fs.readFileSync('input.txt', 'utf8').replace(/\r/g, '').trim().split(/\n\s*\n/, 2);
const rule = algo.replace(/\n/g, '');
const rows = image.split('\n');
if (!/^[.#]{512}$/.test(rule) || rows.some(r => r.length !== rows[0].length || !/^[.#]+$/.test(r)))
  throw Error('invalid enhancement algorithm or image');
function key(x, y) { return x + ',' + y; }
let different = new Set();
rows.forEach((row, y) => [...row].forEach((c, x) => { if (c === '#') different.add(key(x, y)); }));
let background = 0;
for (let step = 0; step < STEPS; ++step) {
  const nextBackground = Number(rule[background ? 511 : 0] === '#');
  const output = new Set();
  let left = Infinity, right = -Infinity, top = Infinity, bottom = -Infinity;
  for (const point of different) {
    const [x,y] = point.split(',').map(Number);
    left = Math.min(left,x); right = Math.max(right,x);
    top = Math.min(top,y); bottom = Math.max(bottom,y);
  }
  for (let y = top - 1; y <= bottom + 1; ++y) {
    for (let x = left - 1; x <= right + 1; ++x) {
      let index = 0;
      for (let dy = -1; dy <= 1; ++dy) for (let dx = -1; dx <= 1; ++dx)
        index = 2 * index + (background ^ Number(different.has(key(x + dx, y + dy))));
      if (Number(rule[index] === '#') !== nextBackground) output.add(key(x,y));
    }
  }
  background = nextBackground;
  different = output;
}
console.log(background ? 'infinite' : different.size);
