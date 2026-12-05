// 2023 Day 1 Part 1: Trebuchet?!
// Original story: https://adventofcode.com/2023/day/1
// Problem: Sum two-digit calibration values from first and last numeric digit.
// Approach: Extract digits per line and combine endpoints.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import { readFileSync } from "node:fs";
let total = 0;
for (const line of readFileSync("input.txt", "utf8").trim().split("\n")) {
  const digits = line.match(/\d/g);
  if (digits) total += Number(digits[0] + digits[digits.length - 1]);
}
console.log(total);
