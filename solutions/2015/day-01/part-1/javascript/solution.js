// 2015 Day 1 Part 1: Not Quite Lisp
// Original story: https://adventofcode.com/2015/day/1
// Problem: Compute Santa's final floor from parentheses.
// Approach: Sum +1 for opening and -1 for closing.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const data = fs.readFileSync("input.txt", "utf8").trim();
let up = 0, down = 0;
for (const ch of data) ch === "(" ? up++ : down++;
console.log(up - down);
