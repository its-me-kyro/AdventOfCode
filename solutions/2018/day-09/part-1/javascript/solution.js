// 2018 Day 9 Part 1: Marble Mania
// Original story: https://adventofcode.com/2018/day/9
// Problem: Find high score in marble game.
// Approach: Use deque rotations for normal insertion and special multiple-of-23 removal.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const PART = 1;
const text = fs.readFileSync('input.txt', 'utf8');
const parsed = text.match(/(\d+) players; last marble is worth (\d+) points/);
if (!parsed) throw new Error('Invalid marble rules');
const players = Number(parsed[1]), limit = Number(parsed[2]) * (PART===2 ? 100 : 1);
if (players<1 || !Number.isSafeInteger(limit) || limit>=2**32) throw new Error('Invalid circle size');
const previous=new Uint32Array(limit+1), next=new Uint32Array(limit+1);
const scores=Array(players).fill(0n);
let current=0;
for (let marble=1; marble<=limit; ++marble) {
  if (marble%23!==0) {
    const left=next[current], right=next[left];
    previous[marble]=left; next[marble]=right;
    next[left]=marble;previous[right]=marble;
    current=marble;
  } else {
    let removed=current;
    for (let i=0; i<7; ++i) removed=previous[removed];
    const left=previous[removed],right=next[removed];
    next[left]=right;previous[right]=left;
    scores[(marble-1)%players]+=BigInt(marble)+BigInt(removed);
    current=right;
  }
}
console.log(scores.reduce((a,b)=>a>b?a:b,0n).toString());
