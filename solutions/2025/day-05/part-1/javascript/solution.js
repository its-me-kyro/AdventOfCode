// 2025 Day 5 Part 1: Cafeteria
// Original story: https://adventofcode.com/2025/day/5
// Problem: Count available ingredient IDs falling in fresh ranges.
// Approach: Merge inclusive intervals and check each queried ID.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("fs");
const PART = 1;
const text = fs.readFileSync("input.txt", "utf8").replace(/\r/g, "");
const [a,b='']=text.trim().split(/\n\s*\n/);const ranges=a.split('\n').map(s=>s.split('-').map(BigInt)).sort((x,y)=>x[0]<y[0]?-1:x[0]>y[0]?1:0);
const merged=[];for(const [l,h] of ranges){const last=merged.at(-1);if(last&&l<=last[1]+1n){if(h>last[1])last[1]=h;}else merged.push([l,h]);}
let answer=PART===1?BigInt(b.trim().split(/\s+/).filter(Boolean).map(BigInt).filter(x=>merged.some(([l,h])=>l<=x&&x<=h)).length):merged.reduce((s,[l,h])=>s+h-l+1n,0n);console.log(answer.toString());
