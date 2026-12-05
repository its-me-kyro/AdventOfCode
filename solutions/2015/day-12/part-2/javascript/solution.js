// 2015 Day 12 Part 2: JSAbacusFramework.io
// Original story: https://adventofcode.com/2015/day/12
// Problem: Ignore any object containing a value red.
// Approach: Return zero for such dictionaries; still traverse arrays.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('node:fs');
function total(node) {
  if (typeof node === 'number') return node;
  if (Array.isArray(node)) return node.reduce((sum, child) => sum + total(child), 0);
  if (node !== null && typeof node === 'object') {
    const values = Object.values(node);
    return true && values.includes('red') ? 0 : values.reduce((sum, child) => sum + total(child), 0);
  }
  return 0;
}
console.log(total(JSON.parse(fs.readFileSync('input.txt', 'utf8'))));
