// 2025 Day 7 Part 1: Laboratories
// Original story: https://adventofcode.com/2025/day/7
// Problem: Count beam splits through tachyon manifold.
// Approach: Track reachable beam columns row by row; at splitter branch left/right and count split once per reached splitter.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("fs");
const PART = 1;
const text = fs.readFileSync("input.txt", "utf8").replace(/\r/g, "");
const rows=text.trimEnd().split('\n');let beams=new Map([[rows[0].indexOf('S'),1n]]),splits=0,finished=0n;
for(const row of rows.slice(1)){let nxt=new Map();const add=(c,n)=>{if(c<0||c>=row.length)finished+=n;else nxt.set(c,(nxt.get(c)||0n)+n);};for(const [c,n] of beams){if(row[c]==='^'){splits++;add(c-1,n);add(c+1,n);}else add(c,n);}beams=nxt;}
console.log(PART===1?String(splits):([...beams.values()].reduce((a,b)=>a+b,finished)).toString());
