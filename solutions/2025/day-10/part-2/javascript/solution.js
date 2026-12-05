// 2025 Day 10 Part 2: Factory
// Original story: https://adventofcode.com/2025/day/10
// Problem: Find minimum presses to satisfy joltage counters.
// Approach: Solve nonnegative integer linear equations minimizing sum of button counts via branch-and-bound or ILP; verify exact solution.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("fs");
const PART = 2;
const text = fs.readFileSync("input.txt", "utf8").replace(/\r/g, "");
let ans=0;
for(const line of text.split('\n').filter(s=>s.trim())){const lights=line.match(/\[([^\]]+)\]/)[1],target=line.match(/\{([^}]+)\}/)[1].split(',').map(Number),n=target.length,buttons=[...line.matchAll(/\(([^)]+)\)/g)].map(m=>m[1].split(',').map(Number)),groups=new Map();function generate(i,count,cost){if(i===buttons.length){let key=count.map(v=>v%2).join('');if(!groups.has(key))groups.set(key,[]);groups.get(key).push([count.slice(),cost]);return;}generate(i+1,count,cost);for(const j of buttons[i])count[j]++;generate(i+1,count,cost+1);for(const j of buttons[i])count[j]--; }generate(0,Array(n).fill(0),0);
if(PART===1){let key=[...lights].map(c=>c==='#'?1:0).join('');ans+=Math.min(...groups.get(key).map(a=>a[1]));continue;}const memo=new Map();function solve(t){if(t.every(v=>v===0))return 0;let key=t.join(',');if(memo.has(key))return memo.get(key);let best=Infinity;for(const [c,cost] of groups.get(t.map(v=>v%2).join(''))||[]){if(c.every((v,i)=>v<=t[i]))best=Math.min(best,cost+2*solve(t.map((v,i)=>(v-c[i])/2)));}memo.set(key,best);return best;}let value=solve(target);if(!Number.isFinite(value))throw Error('No valid press counts');ans+=value;}
console.log(ans);
