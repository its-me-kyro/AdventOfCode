// 2025 Day 1 Part 2: Secret Entrance
// Original story: https://adventofcode.com/2025/day/1
// Problem: Count every zero crossing including intermediate clicks.
// Approach: For right moves count multiples of 100 in (position,position+distance]; for left count multiples in [position-distance,position), then update modulo.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
let pos=50,ans=0;for(const l of text.split(/\r?\n/)){const n=Number(l.slice(1)),d=l[0]==='R'?n:-n;if(PART===2)ans+=d>=0?Math.floor((pos+d)/100)-Math.floor(pos/100):Math.floor((pos-1)/100)-Math.floor((pos+d-1)/100);pos=((pos+d)%100+100)%100;if(PART===1&&pos===0)ans++;}console.log(ans);
