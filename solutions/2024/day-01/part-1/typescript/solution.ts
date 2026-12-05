// 2024 Day 1 Part 1: Historian Hysteria
// Original story: https://adventofcode.com/2024/day/1
// Problem: Sum distances between sorted location lists.
// Approach: Sort each column and sum paired absolute differences.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import { readFileSync } from "node:fs";
const left: number[] = [];
const right: number[] = [];
for (const line of readFileSync("input.txt", "utf8").trim().split("\n")) {
  const [a, b] = line.trim().split(/\s+/).map(Number);
  left.push(a); right.push(b);
}
left.sort((a, b) => a - b);
right.sort((a, b) => a - b);
console.log(left.reduce((sum, n, i) => sum + Math.abs(n - right[i]), 0));
