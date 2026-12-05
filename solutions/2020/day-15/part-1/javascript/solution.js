// 2020 Day 15 Part 1: Rambunctious Recitation
// Original story: https://adventofcode.com/2020/day/15
// Problem: Find 2020th number of memory game.
// Approach: Track last occurrence turns excluding current spoken number.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const start=text.split(',').map(Number),target=PART===1?2020:30000000;
if(start.length>=target){console.log(start[target-1]);}else{
 const turns=new Uint32Array(target),outside=new Map();
 function get(n){return n<target?turns[n]:outside.get(n)||0;}
 function set(n,t){if(n<target)turns[n]=t;else outside.set(n,t);}
 for(let i=0;i<start.length-1;i++)set(start[i],i+1);
 let last=start.at(-1);
 for(let t=start.length;t<target;t++){const previous=get(last);set(last,t);last=previous?t-previous:0;}
 console.log(last);
}
