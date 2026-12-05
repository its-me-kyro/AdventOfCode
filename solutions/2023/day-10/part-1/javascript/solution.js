// 2023 Day 10 Part 1: Pipe Maze
// Original story: https://adventofcode.com/2023/day/10
// Problem: Find maximum distance on closed pipe loop.
// Approach: Determine start connections and trace loop; distance is half loop length.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const PART = 1;
const rows = require('node:fs').readFileSync('input.txt','utf8').trimEnd().split(/\r?\n/);
const h=rows.length,w=rows[0].length;
const dy=[-1,0,1,0],dx=[0,1,0,-1];
const connections={'|':[0,2],'-':[1,3],L:[0,1],J:[0,3],'7':[2,3],F:[1,2]};
const edges=(y,x)=>y>=0&&y<h&&x>=0&&x<w?(connections[rows[y][x]]||[]):[];
const sy=rows.findIndex(r=>r.includes('S')),sx=rows[sy].indexOf('S');
const ways=[0,1,2,3].filter(d=>edges(sy+dy[d],sx+dx[d]).includes((d+2)%4));
if(ways.length!==2) throw Error('start does not have two connections');
const seen=new Set([sy*w+sx]);
let y=sy,x=sx,d=ways[0],length=0,area=0n;
for (;;) {
  const a=y+dy[d],b=x+dx[d];
  area+=BigInt(x)*BigInt(a)-BigInt(b)*BigInt(y);length++;
  if(a===sy&&b===sx){
    if((d+2)%4!==ways[1])throw Error('bad return to start');
    break;
  }
  const next=edges(a,b),back=(d+2)%4,key=a*w+b;
  if(seen.has(key)||!next.includes(back))throw Error('broken loop');
  seen.add(key); d=next.find(k=>k!==back); y=a; x=b;
}
if(area<0n)area=-area;
console.log(PART===1?String(length/2):String((area-BigInt(length)+2n)/2n));
