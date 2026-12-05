// 2022 Day 1 Part 2: Calorie Counting
// Original story: https://adventofcode.com/2022/day/1
// Problem: Sum three highest totals.
// Approach: Sort totals or keep a size-three heap.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const elves = fs.readFileSync("input.txt", "utf8").trim().split("\n\n")
  .map((block) => block.split("\n").reduce((s, n) => s + Number(n), 0))
  .sort((a, b) => a - b);
console.log(elves.slice(-3).reduce((a, b) => a + b, 0));
