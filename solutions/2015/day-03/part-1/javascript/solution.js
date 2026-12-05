// 2015 Day 3 Part 1: Perfectly Spherical Houses in a Vacuum
// Original story: https://adventofcode.com/2015/day/3
// Problem: Count houses visited by Santa.
// Approach: Walk grid from origin and insert positions in a set.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const moves = fs.readFileSync("input.txt", "utf8").trim();
const dir = { "^": [0, 1], v: [0, -1], ">": [1, 0], "<": [-1, 0] };
let x = 0, y = 0;
const seen = new Set(["0,0"]);
for (const ch of moves) {
  const [dx, dy] = dir[ch];
  x += dx; y += dy;
  seen.add(x + "," + y);
}
console.log(seen.size);
