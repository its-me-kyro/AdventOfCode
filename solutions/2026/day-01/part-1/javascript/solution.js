// 2026 Day 1 Part 1: Dusty Shed
// Original story: https://adventofcode.com/2026/day/1
// Problem: Find product of the three most frequent container IDs.
// Approach: Build frequency map, sort IDs by descending frequency and multiply first three IDs.
// Provenance: Corrected from uploaded static archive
// Version: 26.5.1

const fs = require("fs");

const numbers = fs.readFileSync("input.txt", "utf8")
    .trim()
    .split(/\s+/)
    .map(Number);

const counts = new Map();

for (const n of numbers) {
    counts.set(n, (counts.get(n) || 0) + 1);
}

const topThree = [...counts.entries()]
    .sort((a, b) => b[1] - a[1])
    .slice(0, 3);

console.log(topThree.reduce((p, [id]) => p * id, 1));
