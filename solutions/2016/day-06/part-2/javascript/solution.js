// 2016 Day 6 Part 2: Signals and Noise
// Original story: https://adventofcode.com/2016/day/6
// Problem: Recover least common letter per column.
// Approach: Choose minimum positive frequency in each column.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

"use strict";
const part = 2;
const rows = require("node:fs").readFileSync("input.txt","utf8").split(/\r?\n/).filter(Boolean);
const width = rows.length ? rows[0].length : 0;
if (rows.some(row => row.length !== width)) throw Error("Message rows must all have the same width");
let result = "";
for (let i=0; i<width; i++) {
    const count = new Map();
    for (const row of rows) count.set(row[i], (count.get(row[i]) || 0) + 1);
    result += [...count.keys()].sort((a,b) => (part === 1 ? count.get(b)-count.get(a) : count.get(a)-count.get(b)) || (a<b?-1:a>b?1:0))[0];
}
console.log(result);
