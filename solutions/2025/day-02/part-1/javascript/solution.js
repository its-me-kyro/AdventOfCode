// 2025 Day 2 Part 1: Gift Shop
// Original story: https://adventofcode.com/2025/day/2
// Problem: Sum invalid IDs made of a repeated half in given ranges.
// Approach: Enumerate relevant decimal halves by length, concatenate each with itself and test range membership.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
let ans=0n;for(const range of text.split(',')){const [lo,hi]=range.split('-').map(BigInt),bad=new Set();for(let len=2;len<=hi.toString().length;len++)for(let k=1;k*2<=len;k++){if(len%k||PART===1&&len!==2*k)continue;let factor=0n;for(let i=0;i<len/k;i++)factor+=10n**BigInt(k*i);let a=(lo+factor-1n)/factor,b=hi/factor,min=10n**BigInt(k-1),max=10n**BigInt(k)-1n;if(a<min)a=min;if(b>max)b=max;for(let i=a;i<=b;i++)bad.add(i*factor);}for(const i of bad)ans+=i;}console.log(ans.toString());
