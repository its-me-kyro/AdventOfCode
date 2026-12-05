// 2026 Day 1 Part 2: Dusty Shed
// Original story: https://adventofcode.com/2026/day/1
// Problem: Find product of the three least frequent IDs.
// Approach: Sort same map ascending and multiply first three IDs; check ties against puzzle rules.
// Provenance: Corrected from uploaded static archive
// Version: 26.5.1

const fs = require("fs");

const input = fs.readFileSync("input.txt", "utf8").trim();

const counts = new Map();

for (const line of input.split(/\s+/)) {
    const id = Number(line);
    counts.set(id, (counts.get(id) || 0) + 1);
}

const leastThree = [...counts.entries()]
    .sort((a, b) => a[1] - b[1])
    .slice(0, 3);

const answer = leastThree.reduce(
    (product, [id]) => product * id,
    1
);

console.log(answer);
