// 2015 Day 18 Part 2: Like a GIF For Your Yard
// Original story: https://adventofcode.com/2015/day/18
// Problem: Keep four corners always lit.
// Approach: Force corners on initially and after each update.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const args = process.argv.slice(2), steps = args[0] === '--steps' ? Number(args[1]) : 100;
let grid = fs.readFileSync('input.txt', 'utf8').trim().split(/\r?\n/)
    .filter(line => line.trim()).map(line => [...line.trim()].map(c => c === '#'));
const height = grid.length, width = grid[0].length;
function enforce(board) {
    if (2 === 2)
        for (const y of [0, height - 1])
            for (const x of [0, width - 1]) board[y][x] = true;
}
enforce(grid);
for (let i = 0; i < steps; ++i) {
    const next = grid.map((row, y) => row.map((on, x) => {
        let count = 0;
        for (let dy = -1; dy <= 1; ++dy)
            for (let dx = -1; dx <= 1; ++dx)
                if ((dy || dx) && grid[y + dy]?.[x + dx]) ++count;
        return count === 3 || (on && count === 2);
    }));
    enforce(next);
    grid = next;
}
console.log(grid.reduce((sum, row) => sum + row.filter(Boolean).length, 0));
