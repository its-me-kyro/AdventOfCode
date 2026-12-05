// 2022 Day 10 Part 2: Cathode-Ray Tube
// Original story: https://adventofcode.com/2022/day/10
// Problem: Draw CRT display.
// Approach: For each cycle light pixel when column is within one of X; render 40-wide rows.
// Provenance: third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source
// Version: 26.5.1

// Glyph data only: Benjamin Soyka, advent-of-code-ocr
// https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a
// MIT License
//
// Copyright (c) 2020, 2025 Benjamin Soyka
//
// Permission is hereby granted, free of charge, to any person obtaining a copy of
// this software and associated documentation files (the "Software"), to deal in
// the Software without restriction, including without limitation the rights to
// use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
// the Software, and to permit persons to whom the Software is furnished to do so,
// subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
// FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
// COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
// IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
// CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

'use strict';
const fs = require('fs');
const PART = 2;
const glyphs = {".##.\n#..#\n#..#\n####\n#..#\n#..#": "A", "###.\n#..#\n###.\n#..#\n#..#\n###.": "B", ".##.\n#..#\n#...\n#...\n#..#\n.##.": "C", "####\n#...\n###.\n#...\n#...\n####": "E", "####\n#...\n###.\n#...\n#...\n#...": "F", ".##.\n#..#\n#...\n#.##\n#..#\n.###": "G", "#..#\n#..#\n####\n#..#\n#..#\n#..#": "H", "###\n.#.\n.#.\n.#.\n.#.\n###": "I", "..##\n...#\n...#\n...#\n#..#\n.##.": "J", "#..#\n#.#.\n##..\n#.#.\n#.#.\n#..#": "K", "#...\n#...\n#...\n#...\n#...\n####": "L", ".##.\n#..#\n#..#\n#..#\n#..#\n.##.": "O", "###.\n#..#\n#..#\n###.\n#...\n#...": "P", "###.\n#..#\n#..#\n###.\n#.#.\n#..#": "R", ".###\n#...\n#...\n.##.\n...#\n###.": "S", "#..#\n#..#\n#..#\n#..#\n#..#\n.##.": "U", "#...\n#...\n.#.#\n..#.\n..#.\n..#.": "Y", "####\n...#\n..#.\n.#..\n#...\n####": "Z"};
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
