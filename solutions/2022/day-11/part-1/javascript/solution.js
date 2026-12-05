// 2022 Day 11 Part 1: Monkey in the Middle
// Original story: https://adventofcode.com/2022/day/11
// Problem: Find product of top two inspection counts after 20 rounds.
// Approach: Simulate item queues, operation and divide-by-three relief, then route by divisibility.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs=require('fs'),part=1;
const flag=process.argv.indexOf('--rounds');
const rounds=flag<0 ? (part===1?20:10000):Number(process.argv[flag+1]);
if(!Number.isSafeInteger(rounds)||rounds<0)throw Error('invalid rounds');
const re=/^Monkey (\d+):\s+Starting items: *([\d, ]*)\s+Operation: new = old ([+*]) (old|\d+)\s+Test: divisible by (\d+)\s+If true: throw to monkey (\d+)\s+If false: throw to monkey (\d+)$/;
const map=new Map();
for(const block of fs.readFileSync('input.txt','utf8').replace(/\r/g,'').trim().split(/\n\s*\n/)){
    const m=re.exec(block.trim());if(!m)throw Error('invalid monkey: '+block);
    const [,i,items,op,rhs,d,yes,no]=m;
    if(map.has(Number(i))||d==='0')throw Error('duplicate monkey or zero divisor');
    map.set(Number(i),{items:items.split(',').filter(v=>v.trim()).map(BigInt),op,
        rhs:rhs==='old'?null:BigInt(rhs),d:BigInt(d),yes:Number(yes),no:Number(no),count:0n});
}
const ids=[...map.keys()].sort((a,b)=>a-b);
if(ids.length<2||ids.some(i=>!map.has(map.get(i).yes)||!map.has(map.get(i).no)))throw Error('invalid targets');
const gcd=(a,b)=>b===0n?a:gcd(b,a%b);
const mod=ids.reduce((a,i)=>{const b=map.get(i).d;return a/gcd(a,b)*b;},1n);
for(let round=0;round<rounds;round++)for(const i of ids){
    const m=map.get(i);
    for(let k=0;k<m.items.length;k++){
        const old=m.items[k],rhs=m.rhs===null?old:m.rhs;
        let worry=m.op==='+'?old+rhs:old*rhs;
        worry=part===1?worry/3n:worry%mod;
        m.count++;map.get(worry%m.d===0n?m.yes:m.no).items.push(worry);
    }
    m.items=[];
}
const counts=ids.map(i=>map.get(i).count).sort((a,b)=>a>b?-1:a<b?1:0);
console.log(String(counts[0]*counts[1]));
