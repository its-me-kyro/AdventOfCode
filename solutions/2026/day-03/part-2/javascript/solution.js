// 2026 Day 3 Part 2: Foggy Forest
// Original story: https://adventofcode.com/2026/day/3
// Problem: Count squares including rotated ones.
// Approach: Enumerate pairs of trees as diagonals, rotate half-difference about midpoint, check integer corners and divide total by two.
// Provenance: Corrected from uploaded static archive
// Version: 26.5.1

const fs = require("fs");

const input = fs.readFileSync("input.txt", "utf8").trim();

const grid = input.split(/\r?\n/);
const height = grid.length;
const width = grid[0].length;

// Store all tree coordinates
const trees = [];

const treeSet = new Set();

for (let y = 0; y < height; y++) {
    for (let x = 0; x < width; x++) {
        if (grid[y][x] === "#") {
            trees.push([x, y]);
            treeSet.add(`${x},${y}`);
        }
    }
}

let count = 0;

// Treat every pair of trees as possible diagonal endpoints
for (let i = 0; i < trees.length; i++) {
    const [x1, y1] = trees[i];

    for (let j = i + 1; j < trees.length; j++) {
        const [x2, y2] = trees[j];

        const dx = x2 - x1;
        const dy = y2 - y1;

        const sx = x1 + x2;
        const sy = y1 + y2;

        // Calculate the other two corners
        const bx = sx - dy;
        const by = sy + dx;

        const cx = sx + dy;
        const cy = sy - dx;

        // All four coordinates must be integers
        if (
            bx % 2 !== 0 ||
            by % 2 !== 0 ||
            cx % 2 !== 0 ||
            cy % 2 !== 0
        ) {
            continue;
        }

        const corner1 = `${bx / 2},${by / 2}`;
        const corner2 = `${cx / 2},${cy / 2}`;

        if (
            treeSet.has(corner1) &&
            treeSet.has(corner2)
        ) {
            count++;
        }
    }
}

// Each square has two diagonals, so divide by 2
const answer = count / 2;

console.log(answer);
