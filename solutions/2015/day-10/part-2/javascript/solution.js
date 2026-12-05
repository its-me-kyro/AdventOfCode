// 2015 Day 10 Part 2: Elves Look, Elves Say
// Original story: https://adventofcode.com/2015/day/10
// Problem: Find length after 50 rounds.
// Approach: Continue the iterative transformation for ten more rounds.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('node:fs');
let sequence = fs.readFileSync('input.txt', 'utf8').trim();
const rounds = process.argv[2] === '--rounds' ? Number(process.argv[3]) : 50;
for (let round = 0; round < rounds; round++) {
  const runs = [];
  for (let i = 0; i < sequence.length;) {
    let end = i + 1;
    while (end < sequence.length && sequence[end] === sequence[i]) end++;
    runs.push(String(end - i) + sequence[i]);
    i = end;
  }
  sequence = runs.join('');
}
console.log(sequence.length);
