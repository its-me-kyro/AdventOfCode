// 2019 Day 3 Part 2: Crossed Wires
// Original story: https://adventofcode.com/2019/day/3
// Problem: Find intersection with smallest combined steps.
// Approach: Store first visit step for each wire and minimize summed steps.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
function trace(line){let x=0,y=0,step=0;const m=new Map();for(const move of line.split(',')){const [dx,dy]={R:[1,0],L:[-1,0],U:[0,1],D:[0,-1]}[move[0]];for(let i=0;i<Number(move.slice(1));i++){x+=dx;y+=dy;step++;const k=`${x},${y}`;if(!m.has(k))m.set(k,step);}}return m;}
const [a,b]=text.split(/\r?\n/).map(trace);let best=Infinity;for(const [k,s] of a)if(k!=='0,0'&&b.has(k)){const [x,y]=k.split(',').map(Number);best=Math.min(best,PART===1?Math.abs(x)+Math.abs(y):s+b.get(k));}console.log(best);
