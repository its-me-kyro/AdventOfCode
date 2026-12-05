// 2021 Day 2 Part 1: Dive!
// Original story: https://adventofcode.com/2021/day/2
// Problem: Compute horizontal position times depth.
// Approach: Apply forward/down/up updates.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
let h = 0, depth = 0;
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\n")) {
  const [cmd, raw] = line.split(" ");
  const n = Number(raw);
  if (cmd === "forward") h += n;
  else if (cmd === "down") depth += n;
  else depth -= n;
}
console.log(h * depth);
