// 2020 Day 12 Part 1: Rain Risk
// Original story: https://adventofcode.com/2020/day/12
// Problem: Find ship Manhattan distance with direct movement.
// Approach: Track heading and position, rotate by quarter turns.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
let x=0,y=0,u=PART===1?1:10,v=PART===1?0:1;for(const l of text.split(/\r?\n/)){const c=l[0],n=Number(l.slice(1));if(c==='F'){x+=u*n;y+=v*n;}else if(c==='L'||c==='R'){for(let i=0;i<n/90;i++)[u,v]=c==='L'?[-v,u]:[v,-u];}else{const [dx,dy]={N:[0,1],S:[0,-1],E:[1,0],W:[-1,0]}[c];if(PART===1){x+=dx*n;y+=dy*n;}else{u+=dx*n;v+=dy*n;}}}console.log(Math.abs(x)+Math.abs(y));
