// 2022 Day 2 Part 1: Rock Paper Scissors
// Original story: https://adventofcode.com/2022/day/2
// Problem: Score moves from strategy guide.
// Approach: Map shapes to 0–2, compute outcome modulo three and add shape score.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const shape = { X: 1, Y: 2, Z: 3 };
const win = new Set(["A Y", "B Z", "C X"]);
const draw = new Set(["A X", "B Y", "C Z"]);
let score = 0;
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\n")) {
  const [a, b] = line.split(" ");
  score += shape[b];
  if (win.has(a + " " + b)) score += 6;
  else if (draw.has(a + " " + b)) score += 3;
}
console.log(score);
