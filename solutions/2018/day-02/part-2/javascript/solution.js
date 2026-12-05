// 2018 Day 2 Part 2: Inventory Management System
// Original story: https://adventofcode.com/2018/day/2
// Problem: Find common letters of IDs differing at one position.
// Approach: Index strings with one position removed, or compare Hamming distance one.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const ids=text.split(/\r?\n/);if(PART===1){let two=0,three=0;for(const id of ids){const m=new Map();for(const c of id)m.set(c,(m.get(c)||0)+1);const a=[...m.values()];two+=a.includes(2);three+=a.includes(3);}console.log(two*three);}else{outer:for(let i=0;i<ids.length;i++)for(let j=i+1;j<ids.length;j++){const a=ids[i],b=ids[j];if(a.length!==b.length)continue;const common=[...a].filter((c,k)=>c===b[k]).join('');if(common.length===a.length-1){console.log(common);break outer;}}}
