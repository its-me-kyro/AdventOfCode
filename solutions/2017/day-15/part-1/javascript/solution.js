// 2017 Day 15 Part 1: Dueling Generators
// Original story: https://adventofcode.com/2017/day/15
// Problem: Count matching low 16 bits across 40 million pairs.
// Approach: Iterate modular generators and compare masked values.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const fs=require('node:fs');
let [a,b]=fs.readFileSync('input.txt','utf8').match(/\d+/g).map(Number);
const args=process.argv.slice(2), n=args.includes('--pairs')?Number(args[args.indexOf('--pairs')+1]):PART===2?5000000:40000000;
let matches=0;
for(let i=0;i<n;i++){
  do {a=a*16807%2147483647;} while(PART===2&&(a&3));
  do {b=b*48271%2147483647;} while(PART===2&&(b&7));
  matches+=(a&65535)===(b&65535);
}
console.log(matches);
