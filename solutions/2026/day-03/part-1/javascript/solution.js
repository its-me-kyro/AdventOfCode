// 2026 Day 3 Part 1: Foggy Forest
// Original story: https://adventofcode.com/2026/day/3
// Problem: Count axis-aligned squares whose corners are trees.
// Approach: For each top/bottom row pair, use row distance as side length and test four corners with sets.
// Provenance: Corrected from uploaded static archive
// Version: 26.5.1

const fs = require("fs");

const input = fs.readFileSync("input.txt", "utf8").trim();

const grid = input.split(/\r?\n/);

const treeSets = grid.map(row => {
    const trees = new Set();

    for (let col = 0; col < row.length; col++) {
        if (row[col] === "#") {
            trees.add(col);
        }
    }

    return trees;
});

let squares = 0;

for (let top = 0; top < grid.length; top++) {
    for (let bottom = top + 1; bottom < grid.length; bottom++) {

        const side = bottom - top;

        const topTrees = treeSets[top];
        const bottomTrees = treeSets[bottom];

        for (const left of topTrees) {
            const right = left + side;

            if (
                topTrees.has(right) &&
                bottomTrees.has(left) &&
                bottomTrees.has(right)
            ) {
                squares++;
            }
        }
    }
}

console.log(squares);
