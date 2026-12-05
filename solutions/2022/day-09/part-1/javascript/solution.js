// 2022 Day 9 Part 1: Rope Bridge
// Original story: https://adventofcode.com/2022/day/9
// Problem: Count tail positions of two-knot rope.
// Approach: Move head then adjust tail by sign of each delta when Chebyshev distance exceeds one.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART=1;
const fs=require('node:fs');
const moves={R:[1,0],L:[-1,0],U:[0,1],D:[0,-1]};
const rope=Array.from({length:PART===1?2:10},()=>[0,0]), seen=new Set(['0,0']);
for(const line of fs.readFileSync('input.txt','utf8').split(/\r?\n/)){
  if(!line.trim()) continue;
  const m=line.match(/^\s*([RLUD])\s+(\d+)\s*$/);
  if(!m||!Number.isSafeInteger(Number(m[2]))) throw Error('Invalid move');
  const [dx,dy]=moves[m[1]];
  for(let n=Number(m[2]);n>0;--n){
    rope[0][0]+=dx;rope[0][1]+=dy;
    for(let i=1;i<rope.length;++i){
      const a=rope[i-1][0]-rope[i][0],b=rope[i-1][1]-rope[i][1];
      if(Math.max(Math.abs(a),Math.abs(b))<=1) break;
      rope[i][0]+=Math.sign(a);rope[i][1]+=Math.sign(b);
    }
    seen.add(rope.at(-1).join(','));
  }
}
console.log(seen.size);
