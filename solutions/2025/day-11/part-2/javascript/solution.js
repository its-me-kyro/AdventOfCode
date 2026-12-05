// 2025 Day 11 Part 2: Reactor
// Original story: https://adventofcode.com/2025/day/11
// Problem: Count paths from svr to out visiting dac and fft.
// Approach: DP with two-bit visited mask; accept out only when both flags set.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("fs");
const PART = 2;
const text = fs.readFileSync("input.txt", "utf8").replace(/\r/g, "");
const g=new Map(text.trim().split('\n').filter(Boolean).map(s=>{const [a,b]=s.split(':');return [a,b.trim().split(/\s+/).filter(Boolean)];})),memo=new Map();function count(v,m){if(v==='dac')m|=1;if(v==='fft')m|=2;if(v==='out')return PART===1||m===3?1n:0n;let key=v+':'+m;if(memo.has(key))return memo.get(key);let n=0n;for(const w of g.get(v)||[])n+=count(w,m);memo.set(key,n);return n;}console.log(count(PART===1?'you':'svr',0).toString());
