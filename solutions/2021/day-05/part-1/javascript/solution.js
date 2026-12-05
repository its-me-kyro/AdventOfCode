// 2021 Day 5 Part 1: Hydrothermal Venture
// Original story: https://adventofcode.com/2021/day/5
// Problem: Count overlaps of horizontal/vertical segments.
// Approach: Enumerate inclusive integer points and count frequency.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const fs = require("node:fs"), points = new Map();
for (const line of fs.readFileSync("input.txt", "utf8").split(/\r?\n/)) {
    if (!line.trim()) continue;
    const m = line.match(/^\s*(-?\d+),(-?\d+)\s*->\s*(-?\d+),(-?\d+)\s*$/);
    if (!m) throw Error("Malformed segment");
    const [x,y,a,b] = m.slice(1).map(Number), dx=a-x, dy=b-y;
    if (![x,y,a,b,dx,dy].every(Number.isSafeInteger)) throw Error("Coordinate outside exact integer range");
    if (dx && dy) {
        if (PART===1) continue;
        if (Math.abs(dx)!==Math.abs(dy)) throw Error("Expected horizontal, vertical or 45-degree segment");
    }
    for (let k=0; k<=Math.max(Math.abs(dx),Math.abs(dy)); ++k) {
        const key = (x+k*Math.sign(dx))+","+(y+k*Math.sign(dy));
        points.set(key,(points.get(key)||0)+1);
    }
}
console.log([...points.values()].filter(n=>n>=2).length);
