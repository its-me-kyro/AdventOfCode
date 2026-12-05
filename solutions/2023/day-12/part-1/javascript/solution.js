// 2023 Day 12 Part 1: Hot Springs
// Original story: https://adventofcode.com/2023/day/12
// Problem: Count assignments of unknown springs matching damaged group lengths.
// Approach: Memoized DP over character index, group index and current run length.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const PART=1;
function count(row,groups){
  const width=row.length+1;
  let states=new Map([[0,1n]]);
  for(const c of row+'.'){
    const next=new Map();
    const add=(k,n)=>next.set(k,(next.get(k)||0n)+n);
    for(const [k,n] of states){
      const i=Math.floor(k/width),run=k%width;
      if(c!=='#'){
        if(run===0) add(i*width,n);
        else if(i<groups.length&&run===groups[i])add((i+1)*width,n);
      }
      if(c!=='.'&&i<groups.length&&run<groups[i])add(k+1,n);
    }
    states=next;
  }
  return states.get(groups.length*width)||0n;
}
let result=0n;
for(const line of require('node:fs').readFileSync('input.txt','utf8').split(/\r?\n/)){
  if(!line.trim())continue;
  let [row,nums]=line.trim().split(/\s+/);
  let groups=nums.split(',').map(Number);
  if(PART===2){ row=Array(5).fill(row).join('?'); groups=Array(5).fill(groups).flat(); }
  result+=count(row,groups);
}
console.log(String(result));
