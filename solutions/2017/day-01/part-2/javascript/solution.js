// 2017 Day 1 Part 2: Inverse Captcha
// Original story: https://adventofcode.com/2017/day/1
// Problem: Match halfway-around digit instead.
// Approach: Use offset n/2 in the same circular comparison.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const s = fs.readFileSync("input.txt", "utf8").trim();
const half = s.length / 2;
let total = 0;
for (let i = 0; i < s.length; i++) {
  if (s[i] === s[(i + half) % s.length]) total += Number(s[i]);
}
console.log(total);
