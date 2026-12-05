// 2021 Day 10 Part 2: Syntax Scoring
// Original story: https://adventofcode.com/2021/day/10
// Problem: Find median completion score for incomplete lines.
// Approach: For uncorrupted incomplete stack, fold missing closers with score*5+value.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('node:fs');
const part = 2;
const opening = '([{<', closing = ')]}>';
const penalty = [3n, 57n, 1197n, 25137n];
let corruption = 0n;
const scores = [];
for (const row of fs.readFileSync('input.txt', 'utf8').split(/\r?\n/)) {
    const stack = [];
    let corrupted = false;
    for (const ch of row.trim()) {
        let k = opening.indexOf(ch);
        if (k !== -1) { stack.push(k); continue; }
        k = closing.indexOf(ch);
        if (k === -1) throw Error('Unexpected character in bracket sequence');
        if (stack.pop() !== k) {
            corruption += penalty[k];
            corrupted = true;
            break;
        }
    }
    if (!corrupted && stack.length) {
        let score = 0n;
        while (stack.length) score = score * 5n + BigInt(stack.pop() + 1);
        scores.push(score);
    }
}
if (part === 1) console.log(corruption.toString());
else {
    if (!scores.length) throw Error('No incomplete lines');
    scores.sort((a,b) => a < b ? -1 : a > b ? 1 : 0);
    console.log(scores[Math.floor(scores.length / 2)].toString());
}
