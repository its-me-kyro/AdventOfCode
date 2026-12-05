// 2017 Day 11 Part 1: Hex Ed
// Original story: https://adventofcode.com/2017/day/11
// Problem: Find hex-grid distance after path.
// Approach: Track cube coordinates and use max absolute coordinate.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require("node:fs");
const steps={n:[0,1,-1],ne:[1,0,-1],se:[1,-1,0],s:[0,-1,1],sw:[-1,0,1],nw:[-1,1,0]};
let x=0,y=0,z=0,furthest=0;
const data=fs.readFileSync("input.txt","utf8").trim();
for(const step of data?data.split(","):[]) {
  const [dx,dy,dz]=steps[step.trim()];
  x+=dx;y+=dy;z+=dz;
  furthest=Math.max(furthest,Math.abs(x),Math.abs(y),Math.abs(z));
}
console.log(1===1?Math.max(Math.abs(x),Math.abs(y),Math.abs(z)):furthest);
