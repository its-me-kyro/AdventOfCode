// 2024 Day 1 Part 2: Historian Hysteria
// Original story: https://adventofcode.com/2024/day/1
// Problem: Calculate similarity score.
// Approach: Count right-column frequencies and sum each left value times its frequency.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const left = [], right = [];
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\n")) {
  const [a, b] = line.trim().split(/\s+/).map(Number);
  left.push(a); right.push(b);
}
const counts = new Map();
for (const n of right) counts.set(n, (counts.get(n) || 0) + 1);
let total = 0;
for (const n of left) total += n * (counts.get(n) || 0);
console.log(total);
