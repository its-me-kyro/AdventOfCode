// 2015 Day 20 Part 1: Infinite Elves and Infinite Houses
// Original story: https://adventofcode.com/2015/day/20
// Problem: Find first house receiving enough presents.
// Approach: Sieve divisors: elf e contributes 10e to every multiple; find first threshold hit.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const {readFileSync} = require('node:fs');
const target = Number(readFileSync('input.txt', 'utf8').trim());
const limited = 1 === 2;
const factor = limited ? 11 : 10;
// The house's own elf alone supplies enough at this ceiling.
const limit = Math.max(1, Math.ceil(target / factor));
const gifts = new Float64Array(limit + 1);
for (let elf = 1; elf <= limit; elf++) {
    const stop = limited ? Math.min(limit, 50 * elf) : limit;
    for (let house = elf; house <= stop; house += elf) {
        gifts[house] += factor * elf;
    }
}
for (let house = 1; house <= limit; house++) {
    if (gifts[house] >= target) { console.log(house); break; }
}
