// 2019 Day 12 Part 1: The N-Body Problem
// Original story: https://adventofcode.com/2019/day/12
// Problem: Compute total energy after 1000 steps.
// Approach: Apply pairwise gravity then position updates, sum potential*kinetic energy.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const part=1;
const axes=[[],[],[]];
for(const line of require('fs').readFileSync('input.txt','utf8').trim().split(/\r?\n/)){if(!line.trim())continue;line.match(/-?\d+/g).map(Number).forEach((x,i)=>axes[i].push(x));}
function tick(x,v){for(let i=0;i<x.length;i++)for(let j=0;j<i;j++){let g=Math.sign(x[j]-x[i]);v[i]+=g;v[j]-=g;}for(let i=0;i<x.length;i++)x[i]+=v[i];}
function period(x){let start=x.slice(), v=x.map(()=>0), n=0n; do{tick(x,v);n++;}while(!x.every((q,i)=>q===start[i]&&!v[i]));return n;}
function gcd(a,b){while(b)[a,b]=[b,a%b];return a;}
if(part===2)console.log(axes.map(period).reduce((a,b)=>a/gcd(a,b)*b,1n).toString());
else{const vs=axes.map(a=>a.map(()=>0));let n=process.argv[3]===undefined?1000:Number(process.argv[3]);for(let k=0;k<n;k++)axes.forEach((x,i)=>tick(x,vs[i]));let e=0;for(let i=0;i<axes[0].length;i++)e+=axes.reduce((s,a)=>s+Math.abs(a[i]),0)*vs.reduce((s,a)=>s+Math.abs(a[i]),0);console.log(e);}
