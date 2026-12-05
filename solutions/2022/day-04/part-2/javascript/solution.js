// 2022 Day 4 Part 2: Camp Cleanup
// Original story: https://adventofcode.com/2022/day/4
// Problem: Count any overlap.
// Approach: Check max starts <= min ends.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART=2;
const fs=require('node:fs');
let answer=0;
for(const line of fs.readFileSync('input.txt','utf8').split(/\r?\n/)){
  if(!line.trim()) continue;
  const m=line.match(/^\s*(\d+)-(\d+),(\d+)-(\d+)\s*$/);
  if(!m) throw Error('Invalid interval pair');
  const [a,b,c,d]=m.slice(1).map(BigInt);
  if(a>b || c>d) throw Error('Reversed interval');
  if(PART===1 ? (a<=c && d<=b)||(c<=a && b<=d) : (a<=d && c<=b)) ++answer;
}
console.log(answer);
