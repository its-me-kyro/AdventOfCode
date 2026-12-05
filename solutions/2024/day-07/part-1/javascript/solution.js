// 2024 Day 7 Part 1: Bridge Repair
// Original story: https://adventofcode.com/2024/day/7
// Problem: Sum targets reachable with left-to-right addition/multiplication.
// Approach: DFS or DP over index and accumulator, respecting order.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const fs=require('node:fs');let total=0n;
for(const line of fs.readFileSync('input.txt','utf8').split(/\r?\n/)){
 if(!line.trim())continue;
 const [a,b]=line.split(':'),goal=BigInt(a),nums=b.trim().split(/\s+/).map(BigInt);
 if(goal<0n||nums.some(n=>n<0n))throw new Error('expected nonnegative puzzle integers');
 const scale=nums.map(n=>10n**BigInt(n.toString().length)),memo=nums.map(()=>new Map());
 function fits(i,t){
  const n=nums[i];if(i===0)return t===n;
  if(n===0n&&t===0n)return true;
  if(memo[i].has(t))return memo[i].get(t);
  const ok=t>=n&&fits(i-1,t-n)||n!==0n&&t%n===0n&&fits(i-1,t/n)||
    PART===2&&t%scale[i]===n&&fits(i-1,t/scale[i]);
  memo[i].set(t,ok);return ok;
 }
 if(fits(nums.length-1,goal))total+=goal;
}
console.log(total.toString());
