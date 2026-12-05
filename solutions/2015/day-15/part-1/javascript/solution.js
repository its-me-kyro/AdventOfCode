// 2015 Day 15 Part 1: Science for Hungry People
// Original story: https://adventofcode.com/2015/day/15
// Problem: Optimize cookie score using 100 teaspoons.
// Approach: Enumerate integer compositions of 100; clamp four property totals to zero then multiply.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const exactCalories = 1 === 2;
const ingredients = fs.readFileSync('input.txt', 'utf8').trim().split(/\r?\n/)
    .filter(line => line.trim()).map(line => line.split(':')[1].match(/-?\d+/g).map(Number));
function best(index, remaining, totals) {
    const row = ingredients[index];
    if (index === ingredients.length - 1) {
        const score = totals.map((n, i) => n + remaining * row[i]);
        if (exactCalories && score[4] !== 500) return 0n;
        return score.slice(0, 4).reduce((p, n) => p * BigInt(Math.max(0, n)), 1n);
    }
    let result = 0n;
    for (let amount = 0; amount <= remaining; ++amount) {
        const candidate = best(index + 1, remaining - amount, totals.map((n, i) => n + amount * row[i]));
        if (candidate > result) result = candidate;
    }
    return result;
}
console.log(best(0, 100, [0, 0, 0, 0, 0]).toString());
