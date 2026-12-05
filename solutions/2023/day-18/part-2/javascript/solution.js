// 2023 Day 18 Part 2: Lavaduct Lagoon
// Original story: https://adventofcode.com/2023/day/18
// Problem: Decode lengths/directions from hex color.
// Approach: Parse encoded instructions and apply same polygon calculation with large ints.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text=require('fs').readFileSync('input.txt','utf8');
const dirs={R:[1n,0n],D:[0n,1n],L:[-1n,0n],U:[0n,-1n]};
let x=0n,y=0n,cross=0n,boundary=0n;
for(const line of text.split(/\r?\n/)) {
    if(!line.trim())continue;
    let [d,amount,color]=line.trim().split(/\s+/);
    if(PART===2){
        const code=color.slice(2,-1);
        d='RDLU'[Number(code.slice(-1))];
        amount='0x'+code.slice(0,-1);
    }
    const n=BigInt(amount);
    if(n<0n)throw new Error('negative length');
    const [dx,dy]=dirs[d],a=x+dx*n,b=y+dy*n;
    cross+=x*b-y*a;boundary+=n;[x,y]=[a,b];
}
if(x!==0n||y!==0n)throw new Error('open trench');
console.log((((cross<0n?-cross:cross)+boundary)/2n+1n).toString());
