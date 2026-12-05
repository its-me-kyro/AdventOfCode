// 2020 Day 6 Part 1: Custom Customs
// Original story: https://adventofcode.com/2020/day/6
// Problem: Sum group counts of any yes answer.
// Approach: Union character sets within each group.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
let ans=0;for(const b of text.split(/\r?\n\s*\r?\n/)){const a=b.split(/\s+/).map(s=>new Set(s));for(const c of 'abcdefghijklmnopqrstuvwxyz')ans+=PART===1?a.some(s=>s.has(c)):a.every(s=>s.has(c));}console.log(ans);
