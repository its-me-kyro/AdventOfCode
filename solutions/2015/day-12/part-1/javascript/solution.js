// 2015 Day 12 Part 1: JSAbacusFramework.io
// Original story: https://adventofcode.com/2015/day/12
// Problem: Sum every number in JSON.
// Approach: Parse JSON and recursively sum numeric leaves.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('node:fs');
function total(node) {
  if (typeof node === 'number') return node;
  if (Array.isArray(node)) return node.reduce((sum, child) => sum + total(child), 0);
  if (node !== null && typeof node === 'object') {
    const values = Object.values(node);
    return false && values.includes('red') ? 0 : values.reduce((sum, child) => sum + total(child), 0);
  }
  return 0;
}
console.log(total(JSON.parse(fs.readFileSync('input.txt', 'utf8'))));
