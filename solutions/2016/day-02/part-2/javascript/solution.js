// 2016 Day 2 Part 2: Bathroom Security
// Original story: https://adventofcode.com/2016/day/2
// Problem: Decode on the diamond keypad.
// Approach: Use a coordinate map of valid diamond keys with identical movement logic.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const k=PART===1?['123','456','789']:['  1  ',' 234 ','56789',' ABC ','  D  '];let [x,y]=PART===1?[1,1]:[0,2],result='';
for(const line of text.split(/\r?\n/)){for(const c of line){const [dx,dy]={U:[0,-1],D:[0,1],L:[-1,0],R:[1,0]}[c];const a=x+dx,b=y+dy;if(k[b]?.[a]&&k[b][a]!==' '){x=a;y=b;}}result+=k[y][x];}console.log(result);
