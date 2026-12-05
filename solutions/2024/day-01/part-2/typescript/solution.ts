// 2024 Day 1 Part 2: Historian Hysteria
// Original story: https://adventofcode.com/2024/day/1
// Problem: Calculate similarity score.
// Approach: Count right-column frequencies and sum each left value times its frequency.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import { readFileSync } from "node:fs";
const left: number[] = [];
const right: number[] = [];
for (const line of readFileSync("input.txt", "utf8").trim().split("\n")) {
  const [a, b] = line.trim().split(/\s+/).map(Number);
  left.push(a); right.push(b);
}
const counts = new Map<number, number>();
for (const n of right) counts.set(n, (counts.get(n) ?? 0) + 1);
console.log(left.reduce((sum, n) => sum + n * (counts.get(n) ?? 0), 0));
