// 2022 Day 25 Part 1: Full of Hot Air
// Original story: https://adventofcode.com/2022/day/25
// Problem: Sum balanced base-five SNAFU numbers.
// Approach: Decode digits 2,1,0,-1,-2; encode sum by repeated division with carry for remainders 3/4.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs'), digits='=-012', cols=[];
for(const row of fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/)){
 [...row.trim()].reverse().forEach((c,i)=>{const n=digits.indexOf(c);if(n<0)throw Error('invalid digit');cols[i]=(cols[i]||0n)+BigInt(n-2);});
}
let out=[],carry=0n;
function collect(v){const r=((v+2n)%5n+5n)%5n-2n;out.push(digits[Number(r+2n)]);carry=(v-r)/5n;}
for(const x of cols)collect(x+carry);while(carry)collect(carry);
console.log(out.reverse().join('').replace(/^0+/,'')||'0');
