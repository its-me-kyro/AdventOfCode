// 2024 Day 11 Part 1: Plutonian Pebbles
// Original story: https://adventofcode.com/2024/day/11
// Problem: Count stones after 25 blinks.
// Approach: Apply 0→1, split even digit lengths, otherwise multiply by 2024 using frequency map.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const {readFileSync}=require('fs');
const defaultSteps=1===1?25:75;
const args=process.argv.slice(2);
const steps=args.length===0?defaultSteps:Number(args[1]);
if((args.length&& (args.length!==2||args[0]!=='--blinks'||!/^\d+$/.test(args[1])))||!Number.isInteger(steps)||steps<0||steps>200)throw Error('Use --blinks 0..200');
const memo=Array.from({length:steps+1},()=>new Map());
function count(s,left){
    if(!left)return 1n;
    const m=memo[left];if(m.has(s))return m.get(s);
    let total;
    if(s===0n)total=count(1n,left-1);
    else{
        const txt=s.toString(), n=txt.length;
        total=n%2?count(s*2024n,left-1):count(BigInt(txt.slice(0,n/2)),left-1)+count(BigInt(txt.slice(n/2)),left-1);
    }
    m.set(s,total);return total;
}
const tokens=readFileSync('input.txt','utf8').trim().split(/\s+/).filter(Boolean);
if(!tokens.every(s=>/^\d+$/.test(s)))throw Error('Invalid engravings');
console.log(tokens.reduce((sum,s)=>sum+count(BigInt(s),steps),0n).toString());
