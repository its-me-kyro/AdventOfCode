// 2021 Day 21 Part 2: Dirac Dice
// Original story: https://adventofcode.com/2021/day/21
// Problem: Find maximum universe wins with quantum dice.
// Approach: Memoized recursion on positions/scores/turn, weight sums of three dice by multiplicity.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const PART = 2;
const starts = fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/).filter(s => s.trim())
  .map(s => Number(s.slice(s.lastIndexOf(':')+1))-1);
if (starts.length !== 2 || starts.some(x => !Number.isInteger(x) || x < 0 || x >= 10))
  throw Error('expected two starting positions from 1 to 10');
function deterministic(p) {
  const scores=[0,0];
  let rolls=0,turn=0;
  for (;;) {
    let move=0;
    for(let i=0;i<3;++i) move += rolls++ % 100 + 1;
    p[turn]=(p[turn]+move)%10;
    scores[turn]+=p[turn]+1;
    if(scores[turn]>=1000) return scores[1-turn]*rolls;
    turn=1-turn;
  }
}
const weights = [1n,3n,6n,7n,6n,3n,1n];
const memo = new Map();
function quantum(current,other,score,otherScore) {
  const key=(((current*10+other)*21+score)*21+otherScore);
  if(memo.has(key)) return memo.get(key);
  let a=0n,b=0n;
  for(let i=0;i<weights.length;++i) {
    const p=(current+i+3)%10,s=score+p+1,n=weights[i];
    if(s>=21) a+=n;
    else {
      const [o,c]=quantum(other,p,otherScore,s);
      a+=n*c; b+=n*o;
    }
  }
  const answer=[a,b];memo.set(key,answer);return answer;
}
if(PART===1) console.log(deterministic(starts));
else {
  const [a,b]=quantum(starts[0],starts[1],0,0);
  console.log((a>b?a:b).toString());
}
