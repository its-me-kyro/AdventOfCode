// 2021 Day 2 Part 2: Dive!
// Original story: https://adventofcode.com/2021/day/2
// Problem: Track aim and change depth when moving forward.
// Approach: Update aim on down/up and depth += aim*forward distance.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
let h = 0, depth = 0, aim = 0;
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\n")) {
  const [cmd, raw] = line.split(" ");
  const n = Number(raw);
  if (cmd === "forward") { h += n; depth += aim * n; }
  else if (cmd === "down") aim += n;
  else aim -= n;
}
console.log(h * depth);
