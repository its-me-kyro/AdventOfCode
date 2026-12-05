// 2017 Day 17 Part 2: Spinlock
// Original story: https://adventofcode.com/2017/day/17
// Problem: Find value after zero after 50 million insertions.
// Approach: Track insertion position and only update result when position is one.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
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
