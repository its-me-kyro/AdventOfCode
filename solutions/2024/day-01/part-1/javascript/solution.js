// 2024 Day 1 Part 1: Historian Hysteria
// Original story: https://adventofcode.com/2024/day/1
// Problem: Sum distances between sorted location lists.
// Approach: Sort each column and sum paired absolute differences.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const left = [], right = [];
for (const line of fs.readFileSync("input.txt", "utf8").trim().split("\n")) {
  const [a, b] = line.trim().split(/\s+/).map(Number);
  left.push(a); right.push(b);
}
left.sort((a, b) => a - b);
right.sort((a, b) => a - b);
let total = 0;
for (let i = 0; i < left.length; i++) total += Math.abs(left[i] - right[i]);
console.log(total);
