// 2023 Day 15 Part 2: Lens Library
// Original story: https://adventofcode.com/2023/day/15
// Problem: Compute lens focusing power.
// Approach: Maintain 256 ordered boxes; remove or update/append by label, sum indexed focal powers.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const steps = require('fs').readFileSync('input.txt','utf8').replace(/[\r\n]/g,'').split(',');
function hash(s) {
    let h = 0;
    for (const c of s) h = (h + c.charCodeAt(0)) * 17 % 256;
    return h;
}
if (PART === 1) {
    console.log(steps.reduce((sum,step)=>sum+hash(step),0));
} else {
    const boxes = Array.from({length:256},()=>new Map());
    for (const step of steps) {
        if (step.endsWith('-')) {
            const label = step.slice(0,-1);
            boxes[hash(label)].delete(label);
        } else {
            const [label,power] = step.split('=');
            boxes[hash(label)].set(label,BigInt(power));
        }
    }
    let score=0n;
    for (const [i,box] of boxes.entries()) {
        let slot=0;
        for (const power of box.values()) score += BigInt((i+1)*++slot)*power;
    }
    console.log(score.toString());
}
