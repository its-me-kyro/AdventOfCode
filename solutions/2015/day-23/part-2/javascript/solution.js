// 2015 Day 23 Part 2: Opening the Turing Lock
// Original story: https://adventofcode.com/2015/day/23
// Problem: Start a at one.
// Approach: Repeat the interpreter with changed initial state.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const program = fs.readFileSync('input.txt', 'utf8').split(/\r?\n/).filter(line => line.trim())
    .map(line => line.trim().replace(/,/g,'').split(/\s+/));
const registers = {a: 1n, b: 0n};
let ip = 0;
while (0 <= ip && ip < program.length) {
    const [op, r, offset] = program[ip];
    switch (op) {
        case 'jmp': ip += Number(r); break;
        case 'hlf': registers[r] /= 2n; ip++; break;
        case 'tpl': registers[r] *= 3n; ip++; break;
        case 'inc': registers[r]++; ip++; break;
        case 'jie': ip += registers[r] % 2n === 0n ? Number(offset) : 1; break;
        case 'jio': ip += registers[r] === 1n ? Number(offset) : 1; break;
        default: throw new Error('Unknown opcode ' + op);
    }
}
console.log(registers.b.toString());
