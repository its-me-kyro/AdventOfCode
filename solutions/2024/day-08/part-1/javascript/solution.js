// 2024 Day 8 Part 1: Resonant Collinearity
// Original story: https://adventofcode.com/2024/day/8
// Problem: Count antinodes from same-frequency antenna pairs.
// Approach: For pair a,b add a-(b-a) and b+(b-a) within grid.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const g=require('node:fs').readFileSync('input.txt','utf8').trim().split(/\r?\n/),h=g.length,w=g[0].length,groups=new Map();
g.forEach((row,y)=>[...row].forEach((c,x)=>{if(c!=='.'){if(!groups.has(c))groups.set(c,[]);groups.get(c).push([y,x]);}}));
const nodes=new Set();
for(const a of groups.values())for(let i=0;i<a.length;i++)for(let j=i+1;j<a.length;j++){
 const [y,x]=a[i],[v,u]=a[j],dy=v-y,dx=u-x;
 for(const [sy,sx,ty,tx] of [[y,x,-dy,-dx],[v,u,dy,dx]]){
  for(let q=sy+(PART===1?ty:0),p=sx+(PART===1?tx:0);q>=0&&q<h&&p>=0&&p<w;q+=ty,p+=tx){
   nodes.add(q*w+p);if(PART===1)break;
  }
 }
}
console.log(nodes.size);
