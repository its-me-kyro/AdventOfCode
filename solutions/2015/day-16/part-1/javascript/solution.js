// 2015 Day 16 Part 1: Aunt Sue
// Original story: https://adventofcode.com/2015/day/16
// Problem: Identify the matching aunt using exact known traits.
// Approach: Parse each partial record and compare all supplied attributes.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const target = {children: 3, cats: 7, samoyeds: 2, pomeranians: 3, akitas: 0,
    vizslas: 0, goldfish: 5, trees: 3, cars: 2, perfumes: 1};
function matches(name, value) {
    if (1 === 2) {
        if (name === 'cats' || name === 'trees') return value > target[name];
        if (name === 'pomeranians' || name === 'goldfish') return value < target[name];
    }
    return value === target[name];
}
function solve(lines) {
    for (const line of lines) {
        if (!line.trim()) continue;
        const [, id, fields] = line.match(/^Sue\s+(\d+):\s*(.*)$/);
        if (Array.from(fields.matchAll(/(\w+):\s*(\d+)/g))
            .every(([, name, value]) => matches(name, Number(value)))) return Number(id);
    }
    throw new Error('No candidate matches the readings');
}
console.log(solve(fs.readFileSync('input.txt', 'utf8').split(/\r?\n/)));
