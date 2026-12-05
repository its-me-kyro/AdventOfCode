// 2015 Day 4 Part 2: The Ideal Stocking Stuffer
// Original story: https://adventofcode.com/2015/day/4
// Problem: Require six leading zero hex digits.
// Approach: Repeat the same search with the stricter prefix.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

// Local Advent of Code hash-prefix puzzle.
const {readFileSync} = require('node:fs');
const {createHash} = require('node:crypto');
const key = readFileSync('input.txt', 'utf8').trim();
const prefix = '0'.repeat(2 + 4);
for (let i = 1; ; i++) {
    if (createHash('md5').update(key + i).digest('hex').startsWith(prefix)) {
        console.log(i);
        break;
    }
}
