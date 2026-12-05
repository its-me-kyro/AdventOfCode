// 2018 Day 1 Part 1: Chronal Calibration
// Original story: https://adventofcode.com/2018/day/1
// Problem: Sum frequency changes.
// Approach: Sum signed integers.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const nums = fs.readFileSync("input.txt", "utf8").trim().split("\n").map(Number);
console.log(nums.reduce((a, b) => a + b, 0));
