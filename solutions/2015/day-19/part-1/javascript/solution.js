// 2015 Day 19 Part 1: Medicine for Rudolph
// Original story: https://adventofcode.com/2015/day/19
// Problem: Count distinct molecules after one substitution.
// Approach: Find every occurrence of each rule's left side and collect replacements in a set.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const lines = require('node:fs').readFileSync('input.txt','utf8')
    .split(/\r?\n/).map(s=>s.trim()).filter(Boolean);
const molecule=lines.pop();
if (!molecule) throw new Error('Missing molecule');
const variants=new Set();
for (const rule of lines) {
    const [before,after]=rule.split(/\s+=>\s+/);
    if (!before || !after) throw new Error('Malformed rewrite rule');
    for (let i=molecule.indexOf(before);i!==-1;i=molecule.indexOf(before,i+1))
        variants.add(molecule.slice(0,i)+after+molecule.slice(i+before.length));
}
console.log(variants.size);
