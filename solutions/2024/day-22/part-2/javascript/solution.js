// 2024 Day 22 Part 2: Monkey Market
// Original story: https://adventofcode.com/2024/day/22
// Problem: Find four-change sequence maximizing bananas.
// Approach: Track price differences, add each buyer's first occurrence sale price per four-tuple, maximize totals.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs');
const PART=2, flag=process.argv.indexOf('--rounds');
const rounds=flag<0?2000:Number(process.argv[flag+1]);
if(!Number.isSafeInteger(rounds)||rounds<0)throw Error('invalid rounds');
const mask=0xffffff;
function next(s){
    s=(s^(s<<6))&mask;
    s=(s^(s>>>5))&mask;
    return (s^(s<<11))&mask;
}
const ns=fs.readFileSync('input.txt','utf8').trim().split(/\s+/).filter(Boolean);
let total=0n,best=0;
const scores=new Float64Array(19**4), lastSeen=new Uint32Array(scores.length);
ns.forEach((field,id)=>{
    if(!/^\d+$/.test(field))throw Error('seeds must be nonnegative');
    const seed=BigInt(field);
    let s=Number(seed&0xffffffn), prev=Number(seed%10n), key=0;
    for(let i=0;i<rounds;i++){
        s=next(s);
        if(PART===2){
            const price=s%10; key=(key%(19**3))*19+price-prev+9; prev=price;
            if(i>=3&&lastSeen[key]!==id+1){
                lastSeen[key]=id+1;scores[key]+=price;best=Math.max(best,scores[key]);
            }
        }
    }
    total+=rounds?BigInt(s):seed;
});
console.log(PART===1?total.toString():best.toString());
