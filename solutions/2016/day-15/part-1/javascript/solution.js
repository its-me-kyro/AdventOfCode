// 2016 Day 15 Part 1: Timing is Everything
// Original story: https://adventofcode.com/2016/day/15
// Problem: Find earliest capsule release satisfying disc alignments.
// Approach: Solve t+i+start congruent to zero modulo each disc size using incremental CRT.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("node:fs");
const discs = fs.readFileSync("input.txt", "utf8").trim().split(/\r?\n/).filter(line=>line.trim()).map(line=>{
    const [i,size,time,position]=line.match(/-?\d+/g).map(BigInt);
    return [i,size,position-time];
});
if (1 === 2) discs.push([discs.reduce((m,[i])=>i>m?i:m,0n)+1n,11n,0n]);
const mod = (a,m)=>(a%m+m)%m;
function extended(a,b) {
    let x=1n,y=0n;
    while(b) {const q=a/b; [a,b]=[b,a-q*b]; [x,y]=[y,x-q*y];}
    return [a,x];
}
let time=0n,step=1n;
for (const [i,size,pos] of discs) {
    const delta=mod(-pos-i,size)-time;
    const [g,inv]=extended(step,size);
    if (delta%g!==0n) throw new Error("Disc constraints are inconsistent");
    const n=size/g;
    time+=step*mod(delta/g*inv,n); step*=n;
}
console.log(String(time));
