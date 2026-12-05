// 2018 Day 1 Part 2: Chronal Calibration
// Original story: https://adventofcode.com/2018/day/1
// Problem: Find first repeated cumulative frequency.
// Approach: Cycle changes from zero and maintain a seen set.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const nums = fs.readFileSync("input.txt", "utf8").trim().split("\n").map(Number);
const seen = new Set([0]);
let freq = 0;
outer: while (true) {
  for (const n of nums) {
    freq += n;
    if (seen.has(freq)) { console.log(freq); break outer; }
    seen.add(freq);
  }
}
