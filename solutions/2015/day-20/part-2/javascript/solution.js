// 2015 Day 20 Part 2: Infinite Elves and Infinite Houses
// Original story: https://adventofcode.com/2015/day/20
// Problem: Elves contribute 11e to only first 50 houses.
// Approach: Limit each sieve loop to 50 multiples and increase search bound if necessary.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const {readFileSync} = require('node:fs');
const target = Number(readFileSync('input.txt', 'utf8').trim());
const limited = 2 === 2;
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
