// 2025 Day 6 Part 2: Trash Compactor
// Original story: https://adventofcode.com/2025/day/6
// Problem: Read numbers vertically by individual character columns instead.
// Approach: Preserve original spaces; split blocks at blank columns and extract digits top-down per column, apply block operator.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("fs");
const PART = 2;
const text = fs.readFileSync("input.txt", "utf8").replace(/\r/g, "");
let rows=text.replace(/\n+$/,'').split('\n'), w=Math.max(...rows.map(r=>r.length));rows=rows.map(r=>r.padEnd(w));let ans=0n;
for(let i=0;i<w;){if(rows.every(r=>r[i]===' ')){i++;continue;}let j=i+1;while(j<w&&rows.some(r=>r[j]!==' '))j++;let op=rows.at(-1).slice(i,j).trim(),nums=[];
if(PART===1){nums=rows.slice(0,-1).map(r=>r.slice(i,j).trim()).filter(Boolean).map(BigInt);}else for(let c=i;c<j;c++){let s=rows.slice(0,-1).map(r=>r[c]).join('').replace(/ /g,'');if(s)nums.push(BigInt(s));}ans+=nums.reduce((a,b)=>op==='*'?a*b:a+b,op==='*'?1n:0n);i=j;}console.log(ans.toString());
