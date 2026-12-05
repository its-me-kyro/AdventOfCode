// 2023 Day 6 Part 1: Wait For It
// Original story: https://adventofcode.com/2023/day/6
// Problem: Multiply number of winning charge times per race.
// Approach: Solve integer inequality h*(T-h)>D with binary search boundaries.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const text=require("node:fs").readFileSync("input.txt","utf8");
const PART=1;
let rows=text.trim().split(/\r?\n/).map(l=>l.split(':')[1].trim().split(/\s+/));
if(PART===2)rows=rows.map(r=>[r.join('')]);
function wins(t,d){
 let lo=0n,hi=t/2n;
 if(hi*(t-hi)<=d)return 0n;
 while(lo<hi){
  const m=(lo+hi)/2n;
  if(m*(t-m)>d)hi=m;else lo=m+1n;
 }
 return t-2n*lo+1n;
}
console.log(rows[0].reduce((a,t,i)=>a*wins(BigInt(t),BigInt(rows[1][i])),1n).toString());
