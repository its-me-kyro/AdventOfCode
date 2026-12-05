// 2023 Day 1 Part 2: Trebuchet?!
// Original story: https://adventofcode.com/2023/day/1
// Problem: Include spelled-out digits and overlapping matches.
// Approach: Scan every character position for digit or word starts, then take endpoints.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const words = { one: "1", two: "2", three: "3", four: "4", five: "5", six: "6", seven: "7", eight: "8", nine: "9" };
function value(line) {
  const found = [];
  for (let i = 0; i < line.length; i++) {
    if (/\d/.test(line[i])) { found.push(line[i]); continue; }
    for (const [word, digit] of Object.entries(words)) {
      if (line.startsWith(word, i)) { found.push(digit); break; }
    }
  }
  return Number(found[0] + found[found.length - 1]);
}
let total = 0;
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\n")) total += value(line);
console.log(total);
