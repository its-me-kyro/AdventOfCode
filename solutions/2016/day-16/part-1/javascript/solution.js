// 2016 Day 16 Part 1: Dragon Checksum
// Original story: https://adventofcode.com/2016/day/16
// Problem: Generate disk data and checksum for size 272.
// Approach: Expand with reverse complemented suffix; trim and reduce equal bit pairs until odd length.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("node:fs");
const seed=fs.readFileSync("input.txt","utf8").trim();
const arg=process.argv.slice(2);
if(arg.length && (arg.length!==2 || arg[0]!=="--size"))throw new Error("Expected --size N");
const size = arg.length ? Number(arg[1]) : 272;
if (!/^[01]+$/.test(seed) || !Number.isSafeInteger(size) || size<=0)
    throw new Error("Expected binary seed and positive disk size");
const lengths=[seed.length], base=[0];
while (lengths.at(-1)<size) lengths.push(lengths.at(-1)*2+1);
for(const c of seed)base.push(base.at(-1)^Number(c));
function prefix(level,count) {
    if(!level)return base[count];
    const n=lengths[level-1];
    if(count<=n)return prefix(level-1,count);
    const tail=count-n-1;
    return prefix(level-1,n-tail)^(tail%2);
}
let block=1, rem=size;
while(rem%2===0){block*=2;rem/=2;}
let previous=0, answer="";
for(let end=block; end<=size; end+=block){
    const current=prefix(lengths.length-1,end);
    answer+=current^previous^Number(block>1);
    previous=current;
}
console.log(answer);
