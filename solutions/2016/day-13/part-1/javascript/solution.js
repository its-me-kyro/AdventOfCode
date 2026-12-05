// 2016 Day 13 Part 1: A Maze of Twisty Little Cubicles
// Original story: https://adventofcode.com/2016/day/13
// Problem: Find shortest path to target in formula-generated maze.
// Approach: Use BFS over nonnegative coordinates; determine open cells by parity of formula bit count.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs=require('node:fs');
const PART = 1;
const favorite=BigInt(fs.readFileSync('input.txt','utf8').trim());
const args=process.argv.slice(2);
let target=[31,39], steps=50;
function count(s) {
  if (!/^\d+$/.test(s || '') || !Number.isSafeInteger(Number(s))) throw Error('Expected a nonnegative safe integer');
  return Number(s);
}
for (let i=0;i<args.length;++i) {
  if (args[i]==='--target') target=[count(args[++i]),count(args[++i])];
  else if (args[i]==='--steps') steps=count(args[++i]);
  else throw Error('Use --target X Y or --steps N');
}
if (favorite<0n) throw Error('Negative favorite number');
function openAt(x,y) {
  const a=BigInt(x), b=BigInt(y);
  let n=a*a+3n*a+2n*a*b+b+b*b+favorite, parity=0;
  while (n!==0n) { n&=n-1n; parity^=1; }
  return parity===0;
}
function solve() {
  if (!openAt(1,1) || (PART===1 && !openAt(...target))) throw Error('Start or requested target is a wall');
  const queue=[[1,1,0]], seen=new Set(['1,1']);
  for (let head=0;head<queue.length;++head) {
    const [x,y,d]=queue[head];
    if (PART===1 && x===target[0] && y===target[1]) return d;
    if (PART===2 && d===steps) continue;
    for (const [nx,ny] of [[x-1,y],[x+1,y],[x,y-1],[x,y+1]]) {
      const k=nx+','+ny;
      if (nx>=0 && ny>=0 && !seen.has(k) && openAt(nx,ny)) {
        seen.add(k);
        queue.push([nx,ny,d+1]);
      }
    }
  }
  if (PART===1) throw Error('Target is unreachable');
  return seen.size;
}
console.log(solve());
