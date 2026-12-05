// 2015 Day 2 Part 1: I Was Told There Would Be No Math
// Original story: https://adventofcode.com/2015/day/2
// Problem: Calculate wrapping paper for boxes.
// Approach: Sum 2(lw+wh+hl) plus smallest face area.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
let total = 0;
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\n")) {
  const [l, w, h] = line.split("x").map(Number).sort((a, b) => a - b);
  total += 2 * (l * w + w * h + h * l) + l * w;
}
console.log(total);
