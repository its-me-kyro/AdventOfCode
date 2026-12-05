// 2022 Day 2 Part 2: Rock Paper Scissors
// Original story: https://adventofcode.com/2022/day/2
// Problem: Second symbol specifies desired outcome.
// Approach: Compute needed shape using opponent plus outcome offset, then score.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const play = { "A X": 3, "A Y": 1, "A Z": 2, "B X": 1, "B Y": 2, "B Z": 3, "C X": 2, "C Y": 3, "C Z": 1 };
const outcome = { X: 0, Y: 3, Z: 6 };
let score = 0;
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\n")) {
  const b = line.split(" ")[1];
  score += play[line] + outcome[b];
}
console.log(score);
