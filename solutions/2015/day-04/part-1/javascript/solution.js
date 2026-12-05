// 2015 Day 4 Part 1: The Ideal Stocking Stuffer
// Original story: https://adventofcode.com/2015/day/4
// Problem: Find the first integer whose MD5 digest with the secret starts with five zero hex digits.
// Approach: Enumerate nonnegative integers in order and hash secret plus decimal index.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

// Local Advent of Code hash-prefix puzzle.
const {readFileSync} = require('node:fs');
const {createHash} = require('node:crypto');
const key = readFileSync('input.txt', 'utf8').trim();
const prefix = '0'.repeat(1 + 4);
for (let i = 1; ; i++) {
    if (createHash('md5').update(key + i).digest('hex').startsWith(prefix)) {
        console.log(i);
        break;
    }
}
