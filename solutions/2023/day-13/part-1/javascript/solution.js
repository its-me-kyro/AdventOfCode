// 2023 Day 13 Part 1: Point of Incidence
// Original story: https://adventofcode.com/2023/day/13
// Problem: Find reflection scores across rows or columns.
// Approach: Compare mirrored row/column pairs at every split; accept zero mismatches.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const PART=1;
const text=require('node:fs').readFileSync('input.txt','utf8').replace(/\r/g,'').trim();
function axes(g,k){
  const result=[];
  for(let at=1;at<g.length;at++){
    let count=0;
    for(let a=at-1,b=at;a>=0&&b<g.length&&count<=k;a--,b++){
      for(let j=0;j<g[a].length;j++)count+=Number(g[a][j]!==g[b][j]);
    }
    if(count===k)result.push(at);
  }
  return result;
}
let result=0;
for(const block of text.split(/\n\n+/)){
  if(!block)continue;
  const g=block.split('\n');
  const trans=Array.from(g[0],(_,x)=>g.map(row=>row[x]));
  const values=[...axes(g,PART-1).map(x=>100*x),...axes(trans,PART-1)];
  if(values.length!==1)throw Error('expected one reflection');
  result+=values[0];
}
console.log(result);
