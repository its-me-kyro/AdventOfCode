// 2017 Day 17 Part 1: Spinlock
// Original story: https://adventofcode.com/2017/day/17
// Problem: Find value after 2017 in circular buffer.
// Approach: Insert each new value at (pos+step)%length+1.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const fs=require('node:fs'), s=Number(fs.readFileSync('input.txt','utf8'));
const args=process.argv.slice(2), n=args.includes('--insertions')?Number(args[args.indexOf('--insertions')+1]):PART===1?2017:50000000;
let pos=0;
if(PART===1){
 const ring=[0];
 for(let i=1;i<=n;i++){pos=(pos+s)%i+1;ring.splice(pos,0,i);}
 console.log(ring[(pos+1)%ring.length]);
} else {
 let afterZero=0;
 for(let i=1;i<=n;i++){pos=(pos+s)%i+1;if(pos===1)afterZero=i;}
 console.log(afterZero);
}
