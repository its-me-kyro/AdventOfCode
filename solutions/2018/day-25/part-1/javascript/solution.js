// 2018 Day 25 Part 1: Four-Dimensional Adventure
// Original story: https://adventofcode.com/2018/day/25
// Problem: Count constellations of 4D points.
// Approach: Union pairs with Manhattan distance at most three, count roots.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text=require('node:fs').readFileSync('input.txt','utf8');
const p=text.trim()?text.trim().split(/\r?\n/).map(s=>s.split(',').map(BigInt)):[];
const parent=p.map((_,i)=>i);
function root(i){while(parent[i]!==i){parent[i]=parent[parent[i]];i=parent[i]}return i;}
for(let i=0;i<p.length;i++)for(let j=0;j<i;j++){
 const d=p[i].reduce((s,a,k)=>s+(a>=p[j][k]?a-p[j][k]:p[j][k]-a),0n);
 if(d<=3n)parent[root(i)]=root(j);
}
console.log(new Set(parent.map((_,i)=>root(i))).size);
