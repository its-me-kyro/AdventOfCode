// 2023 Day 3 Part 2: Gear Ratios
// Original story: https://adventofcode.com/2023/day/3
// Problem: Sum gear ratios for stars adjacent to exactly two numbers.
// Approach: Map each star to distinct adjacent number IDs and multiply when count two.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const a=text.split(/\r?\n/),gears=new Map();let ans=0;for(let y=0;y<a.length;y++)for(const m of a[y].matchAll(/\d+/g)){const n=Number(m[0]);let symbol=false;for(let j=Math.max(0,y-1);j<Math.min(a.length,y+2);j++)for(let i=Math.max(0,m.index-1);i<Math.min(a[j].length,m.index+m[0].length+1);i++){const c=a[j][i];if(!/[0-9.]/.test(c))symbol=true;if(c==='*'){const k=`${i},${j}`;if(!gears.has(k))gears.set(k,[]);gears.get(k).push(n);}}if(symbol)ans+=n;}console.log(PART===1?ans:[...gears.values()].filter(v=>v.length===2).reduce((s,v)=>s+v[0]*v[1],0));
