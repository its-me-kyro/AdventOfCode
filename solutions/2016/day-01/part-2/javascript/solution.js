// 2016 Day 1 Part 2: No Time for a Taxicab
// Original story: https://adventofcode.com/2016/day/1
// Problem: Find first revisited block.
// Approach: Walk one unit at a time and stop on first repeated coordinate.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const steps = fs.readFileSync("input.txt", "utf8").trim().split(", ");
const dirs = [[0, 1], [1, 0], [0, -1], [-1, 0]];
let d = 0, x = 0, y = 0;
const seen = new Set(["0,0"]);
outer: for (const step of steps) {
  d = (d + (step[0] === "R" ? 1 : 3)) % 4;
  const dist = Number(step.slice(1));
  for (let i = 0; i < dist; i++) {
    x += dirs[d][0];
    y += dirs[d][1];
    const key = x + "," + y;
    if (seen.has(key)) { console.log(Math.abs(x) + Math.abs(y)); break outer; }
    seen.add(key);
  }
}
