// 2022 Day 6 Part 1: Tuning Trouble
// Original story: https://adventofcode.com/2022/day/6
// Problem: Find first four distinct consecutive characters.
// Approach: Sliding window with frequency map; return ending index when unique count four.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART=1;
const fs=require('node:fs');
const s=[...fs.readFileSync('input.txt','utf8').trim()];
const wanted=PART===1?4:14;
const last=new Map();
let start=0,answer=-1;
for(let i=0;i<s.length;++i){
  start=Math.max(start,(last.get(s[i])??-1)+1);last.set(s[i],i);
  if(i-start+1===wanted){answer=i+1;break;}
}
console.log(answer);
