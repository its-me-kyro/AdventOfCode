// 2017 Day 15 Part 2: Dueling Generators
// Original story: https://adventofcode.com/2017/day/15
// Problem: Use filtered generators and 5 million pairs.
// Approach: Skip A values not divisible by 4 and B not divisible by 8 before comparing.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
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
