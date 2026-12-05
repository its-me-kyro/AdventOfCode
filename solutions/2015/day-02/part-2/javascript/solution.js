// 2015 Day 2 Part 2: I Was Told There Would Be No Math
// Original story: https://adventofcode.com/2015/day/2
// Problem: Calculate ribbon and bow lengths.
// Approach: Sort dimensions; add twice the two smallest plus volume.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
let total = 0;
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\n")) {
  const [l, w, h] = line.split("x").map(Number).sort((a, b) => a - b);
  total += 2 * (l + w) + l * w * h;
}
console.log(total);
