// 2017 Day 19 Part 1: A Series of Tubes
// Original story: https://adventofcode.com/2017/day/19
// Problem: Collect letters along diagram path.
// Approach: Follow straight until plus junction, then choose valid perpendicular path.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const fs=require('node:fs'), grid=fs.readFileSync('input.txt','utf8').split(/\r?\n/);
let x=grid[0].indexOf('|'),y=0,dx=0,dy=1,letters='',steps=0;
const get=(x,y)=>grid[y]?.[x]??' ';
for(let tile;(tile=get(x,y))!==' ';x+=dx,y+=dy){
 ++steps;
 if(/[A-Za-z]/.test(tile))letters+=tile;
 if(tile==='+'){
  const options=[[-dy,dx],[dy,-dx]].filter(([a,b])=>get(x+a,y+b)!==' ');
  if(!options.length)break;
  if(options.length!==1)throw Error('Ambiguous turn');
  [dx,dy]=options[0];
 }
}
console.log(PART===1?letters:steps);
