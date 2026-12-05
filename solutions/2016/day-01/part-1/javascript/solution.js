// 2016 Day 1 Part 1: No Time for a Taxicab
// Original story: https://adventofcode.com/2016/day/1
// Problem: Compute final Manhattan distance after turns and moves.
// Approach: Update heading modulo four, then add vector times distance.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const steps = fs.readFileSync("input.txt", "utf8").trim().split(", ");
const dirs = [[0, 1], [1, 0], [0, -1], [-1, 0]];
let d = 0, x = 0, y = 0;
for (const step of steps) {
  d = (d + (step[0] === "R" ? 1 : 3)) % 4;
  const dist = Number(step.slice(1));
  x += dirs[d][0] * dist;
  y += dirs[d][1] * dist;
}
console.log(Math.abs(x) + Math.abs(y));
