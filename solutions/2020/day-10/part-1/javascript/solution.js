// 2020 Day 10 Part 1: Adapter Array
// Original story: https://adventofcode.com/2020/day/10
// Problem: Multiply counts of 1- and 3-jolt differences.
// Approach: Sort with outlet zero and device max+3.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const a=text.split(/\s+/).map(Number).sort((a,b)=>a-b);a.unshift(0);a.push(a.at(-1)+3);if(PART===1){let one=0,three=0;for(let i=1;i<a.length;i++){one+=a[i]-a[i-1]===1;three+=a[i]-a[i-1]===3;}console.log(one*three);}else{const m=new Map([[0,1n]]);for(const x of a.slice(1))m.set(x,[1,2,3].reduce((s,d)=>s+(m.get(x-d)||0n),0n));console.log(m.get(a.at(-1)).toString());}
