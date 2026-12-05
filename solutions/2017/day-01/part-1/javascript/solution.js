// 2017 Day 1 Part 1: Inverse Captcha
// Original story: https://adventofcode.com/2017/day/1
// Problem: Sum circular digits matching their successor.
// Approach: Compare each digit to index (i+1)%n.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const s = fs.readFileSync("input.txt", "utf8").trim();
let total = 0;
for (let i = 0; i < s.length; i++) {
  if (s[i] === s[(i + 1) % s.length]) total += Number(s[i]);
}
console.log(total);
