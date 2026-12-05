// 2017 Day 2 Part 1: Corruption Checksum
// Original story: https://adventofcode.com/2017/day/2
// Problem: Sum row max-minus-min.
// Approach: Parse integer rows and subtract extrema.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const rows=text.split(/\r?\n/).map(l=>l.trim().split(/\s+/).map(Number));let ans=0;for(const r of rows){if(PART===1){ans+=Math.max(...r)-Math.min(...r);continue;}outer:for(let i=0;i<r.length;i++)for(let j=0;j<r.length;j++)if(i!==j&&r[j]&&r[i]%r[j]===0){ans+=r[i]/r[j];break outer;}}console.log(ans);
