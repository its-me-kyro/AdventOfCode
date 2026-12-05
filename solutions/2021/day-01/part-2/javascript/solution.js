// 2021 Day 1 Part 2: Sonar Sweep
// Original story: https://adventofcode.com/2021/day/1
// Problem: Count increases of three-value sliding sums.
// Approach: Compare value i with i-3, since other terms cancel.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const nums = fs.readFileSync("input.txt", "utf8").trim().split("\n").map(Number);
let count = 0;
for (let i = 3; i < nums.length; i++) if (nums[i] > nums[i - 3]) count++;
console.log(count);
