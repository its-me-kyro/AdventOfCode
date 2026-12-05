// 2019 Day 14 Part 1: Space Stoichiometry
// Original story: https://adventofcode.com/2019/day/14
// Problem: Find ORE for one FUEL.
// Approach: Expand chemical demand using ceil batches and surplus inventory until only ORE remains.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const part=1, rules=new Map();
function pair(t){const [n,k]=t.trim().split(/\s+/);return [BigInt(n),k];}
for(const line of require('fs').readFileSync('input.txt','utf8').split(/\r?\n/)){if(!line.trim())continue;let [l,r]=line.split('=>');let [n,k]=pair(r);rules.set(k,[n,l.split(',').map(pair)]);}
function ore(fuel){const need=[[fuel,'FUEL']],stock=new Map();let total=0n;while(need.length){let [n,k]=need.pop();if(k==='ORE'){total+=n;continue;}const q=stock.get(k)||0n,use=q<n?q:n;n-=use;stock.set(k,q-use);if(!n)continue;const [s,req]=rules.get(k),m=(n+s-1n)/s;stock.set(k,stock.get(k)+m*s-n);for(const [a,b] of req)need.push([a*m,b]);}return total;}
if(part===1)console.log(ore(1n).toString());
else{const budget=process.argv[3]===undefined?1000000000000n:BigInt(process.argv[3]);let lo=0n,hi=1n;while(ore(hi)<=budget){lo=hi;hi*=2n;}while(hi-lo>1n){const mid=(hi+lo)/2n;if(ore(mid)<=budget)lo=mid;else hi=mid;}console.log(lo.toString());}
