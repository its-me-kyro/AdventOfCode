// 2017 Day 3 Part 1: Spiral Memory
// Original story: https://adventofcode.com/2017/day/3
// Problem: Find Manhattan distance of an integer in square spiral.
// Approach: Find enclosing odd-square ring and distance to nearest side midpoint.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const n=Number(text);if(PART===1){let r=0;while((2*r+1)**2<n)r++;console.log(r? r+Math.min(...[0,1,2,3].map(i=>Math.abs(n-((2*r+1)**2-r-2*r*i)))):0);}else{const cells=new Map([['0,0',1]]),ds=[[1,0],[0,1],[-1,0],[0,-1]];let x=0,y=0,d=0;outer:for(let len=1;;len++)for(let rep=0;rep<2;rep++,d++)for(let k=0;k<len;k++){x+=ds[d%4][0];y+=ds[d%4][1];let v=0;for(let i=-1;i<=1;i++)for(let j=-1;j<=1;j++)v+=cells.get(`${x+i},${y+j}`)||0;if(v>n){console.log(v);break outer;}cells.set(`${x},${y}`,v);}}
