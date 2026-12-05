// 2020 Day 24 Part 1: Lobby Layout
// Original story: https://adventofcode.com/2020/day/24
// Problem: Count black hex tiles after flips.
// Approach: Parse directions in axial coordinates and toggle membership.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const dirs={e:[1,0],w:[-1,0],ne:[1,-1],nw:[0,-1],se:[0,1],sw:[-1,1]};let black=new Set();for(const l of text.split(/\r?\n/)){let x=0,y=0;for(const d of l.match(/[ns]?[ew]/g)){x+=dirs[d][0];y+=dirs[d][1];}const k=`${x},${y}`;if(black.has(k))black.delete(k);else black.add(k);}if(PART===2)for(let t=0;t<100;t++){const m=new Map();for(const k of black){const [x,y]=k.split(',').map(Number);for(const [dx,dy] of Object.values(dirs)){const p=`${x+dx},${y+dy}`;m.set(p,(m.get(p)||0)+1);}}black=new Set([...m].filter(([k,n])=>n===2||n===1&&black.has(k)).map(([k])=>k));}console.log(black.size);
