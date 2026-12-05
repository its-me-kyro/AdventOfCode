// 2021 Day 1 Part 1: Sonar Sweep
// Original story: https://adventofcode.com/2021/day/1
// Problem: Count increases in depth readings.
// Approach: Compare adjacent values.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import { readFileSync } from "node:fs";
const nums = readFileSync("input.txt", "utf8").trim().split("\n").map(Number);
let count = 0;
for (let i = 1; i < nums.length; i++) if (nums[i] > nums[i - 1]) count++;
console.log(count);
