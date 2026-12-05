// 2015 Day 11 Part 1: Corporate Policy
// Original story: https://adventofcode.com/2015/day/11
// Problem: Find next valid password.
// Approach: Increment base-26 strings, skip i/o/l, and check straight plus two distinct nonoverlapping pairs.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('node:fs');
const letters = [...fs.readFileSync('input.txt', 'utf8').trim()].map(c => c.charCodeAt(0) - 97);
function advance(a) {
  let i = a.length - 1;
  while (i >= 0 && a[i] === 25) a[i--] = 0;
  if (i >= 0) a[i]++;
  const forbidden = a.findIndex(c => c === 8 || c === 11 || c === 14);
  if (forbidden >= 0) {
    a[forbidden]++;
    a.fill(0, forbidden + 1);
  }
}
function valid(a) {
  if (!a.some((c, i) => a[i + 1] === c + 1 && a[i + 2] === c + 2)) return false;
  const pairs = new Set();
  for (let i = 0; i + 1 < a.length;) {
    if (a[i] === a[i + 1]) { pairs.add(a[i]); i += 2; }
    else i++;
  }
  return pairs.size >= 2;
}
for (let count = 0; count < 1; count++) {
  do { advance(letters); } while (!valid(letters));
}
console.log(letters.map(c => String.fromCharCode(97 + c)).join(''));
