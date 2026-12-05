// 2023 Day 9 Part 1: Mirage Maintenance
// Original story: https://adventofcode.com/2023/day/9
// Problem: Sum extrapolated next sequence values.
// Approach: Build finite difference rows until zero, sum last values upward.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const text=require("node:fs").readFileSync("input.txt","utf8");
const PART=1;
let answer=0n;
for(const line of text.split(/\r?\n/)){
 if(!line.trim())continue;
 let a=line.trim().split(/\s+/).map(BigInt), boundary=[];
 while(a.length){
  boundary.push(PART===1?a.at(-1):a[0]);
  if(a.every(x=>x===0n))break;
  a=a.slice(1).map((v,i)=>v-a[i]);
 }
 let x=0n;
 for(let i=boundary.length-1;i>=0;--i)x=PART===1?boundary[i]+x:boundary[i]-x;
 answer+=x;
}
console.log(answer.toString());
