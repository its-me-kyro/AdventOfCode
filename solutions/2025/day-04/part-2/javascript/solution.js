// 2025 Day 4 Part 2: Printing Department
// Original story: https://adventofcode.com/2025/day/4
// Problem: Repeatedly remove accessible rolls and count total removed.
// Approach: Queue eligible rolls, delete one at a time and decrement neighboring counts, enqueue newly eligible rolls.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("fs");
const PART = 2;
const text = fs.readFileSync("input.txt", "utf8").replace(/\r/g, "");
const g=text.trim().split('\n').map(s=>[...s]);
let answer=0;
while(true){
  const batch=[];
  for(let r=0;r<g.length;r++)for(let c=0;c<g[r].length;c++)if(g[r][c]==='@'){
    let n=0;for(let a=-1;a<=1;a++)for(let b=-1;b<=1;b++)if((a||b)&&g[r+a]?.[c+b]==='@')n++;
    if(n<4)batch.push([r,c]);
  }
  answer+=batch.length;
  if(PART===1||!batch.length)break;
  for(const [r,c] of batch)g[r][c]='.';
}
console.log(answer);
