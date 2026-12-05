// 2023 Day 7 Part 2: Camel Cards
// Original story: https://adventofcode.com/2023/day/7
// Problem: Treat J as joker for category and lowest rank for tie breaks.
// Approach: Add joker count to largest other group (all jokers special) then classify.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const text=require("node:fs").readFileSync("input.txt","utf8");
const PART=2;
const order=PART===1?'23456789TJQKA':'J23456789TQKA';
const hands=text.trim().split(/\r?\n/).filter(l=>l.trim()).map(l=>{
 const [h,b]=l.trim().split(/\s+/),m=new Map();
 for(const c of h)m.set(c,(m.get(c)||0)+1);
 const j=PART===2?(m.get('J')||0):0;
 if(PART===2)m.delete('J');
 const s=[...m.values()].sort((a,b)=>b-a);
 while(s.length<5)s.push(0);
 s[0]+=j;
 return [s.concat([...h].map(x=>order.indexOf(x))),BigInt(b)];
});
hands.sort((a,b)=>{for(let i=0;i<10;i++)if(a[0][i]!==b[0][i])return a[0][i]-b[0][i];return 0;});
console.log(hands.reduce((a,h,i)=>a+BigInt(i+1)*h[1],0n).toString());
