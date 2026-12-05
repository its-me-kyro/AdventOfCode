// 2022 Day 10 Part 1: Cathode-Ray Tube
// Original story: https://adventofcode.com/2022/day/10
// Problem: Sum signal strengths at specified cycles.
// Approach: Track X per cycle; addx takes two cycles then changes X.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('fs');
const PART = 1;
const glyphs = {};
const text = fs.readFileSync('input.txt', 'utf8').trim();
let x = 1n, signal = 0n, cycle = 0;
const dots = [];
for (const line of text ? text.split(/\r?\n/) : []) {
    const m = /^\s*addx\s+([+-]?\d+)\s*$/.exec(line);
    if (!m && line.trim() !== 'noop') throw Error('invalid instruction: '+line);
    for (let i=0; i<(m?2:1); i++) {
        const col = BigInt(cycle % 40);
        if (PART === 2 && cycle < 240) dots.push(col >= x-1n && col <= x+1n ? '#' : '.');
        cycle++;
        if (cycle <= 220 && cycle % 40 === 20) signal += BigInt(cycle)*x;
    }
    if (m) x += BigInt(m[1]);
}
if (PART === 1) console.log(String(signal));
else {
    const rows = dots.join('').match(/.{1,40}/g) || [];
    let letters = '', start = -1;
    if (dots.length === 240 && !process.argv.includes('--raster')) {
        for (let c=0;c<=40;c++) {
            const lit = c < 40 && rows.some(row=>row[c]==='#');
            if (lit && start < 0) start = c;
            if (!lit && start >= 0) {
                const letter = glyphs[rows.map(row=>row.slice(start,c)).join('\n')];
                if (!letter) { letters=''; break; }
                letters += letter; start = -1;
            }
        }
    }
    console.log(letters || rows.join('\n'));
}
