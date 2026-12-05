// 2020 Day 5 Part 1: Binary Boarding
// Original story: https://adventofcode.com/2020/day/5
// Problem: Find maximum seat ID.
// Approach: Translate F/L to zero and B/R to one, parse binary.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const a=text.split(/\r?\n/).map(s=>parseInt(s.replace(/[FL]/g,'0').replace(/[BR]/g,'1'),2)).sort((a,b)=>a-b);if(PART===1)console.log(a.at(-1));else{const i=a.findIndex((x,i)=>i>0&&x-a[i-1]===2);if(i<0)throw Error('no seat');console.log(a[i]-1);}
