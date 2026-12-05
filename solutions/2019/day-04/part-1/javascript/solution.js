// 2019 Day 4 Part 1: Secure Container
// Original story: https://adventofcode.com/2019/day/4
// Problem: Count six-digit nondecreasing passwords with adjacent equal digits.
// Approach: Enumerate range and inspect digit runs.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const EXACT=false;


const fs=require("node:fs");
const m=/^(\d+)-(\d+)$/.exec(fs.readFileSync("input.txt","utf8").trim());
if(!m) throw Error("expected a low-high range");
const lo=BigInt(m[1]),hi=BigInt(m[2]);
if(lo>hi) throw Error("range must be ascending");
let count=0;
for(let n=Number(lo>100000n?lo:100000n),end=Number(hi<999999n?hi:999999n);n<=end;n++){
    const s=String(n),runs=[];
    let rising=true;
    for(let i=0;i<s.length;i++){
        if(i&&s[i]<s[i-1]) {rising=false;break;}
        if(i&&s[i]===s[i-1]) runs[runs.length-1]++;
        else runs.push(1);
    }
    if(rising&&runs.some(k=>EXACT?k===2:k>=2)) count++;
}
console.log(count);
