// 2015 Day 17 Part 2: No Such Thing as Too Much
// Original story: https://adventofcode.com/2015/day/17
// Problem: Count solutions using the fewest containers.
// Approach: Track counts by number chosen and return the first nonzero bucket.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const args = process.argv.slice(2);
const target = args[0] === '--liters' ? Number(args[1]) : 150;
const contents = fs.readFileSync('input.txt', 'utf8').trim();
const sizes = contents ? contents.split(/\s+/).map(Number) : [];
const ways = Array.from({length: target + 1}, () => Array(sizes.length + 1).fill(0n));
ways[0][0] = 1n;
// Traverse backward to count physically distinct containers at most once each.
for (const [index, size] of sizes.entries())
    for (let volume = target; volume >= size; --volume)
        for (let count = index + 1; count >= 1; --count)
            ways[volume][count] += ways[volume - size][count - 1];
const answers = ways[target];
const result = 2 === 1 ? answers.reduce((a, b) => a + b, 0n) : (answers.find(n => n > 0n) ?? 0n);
console.log(result.toString());
