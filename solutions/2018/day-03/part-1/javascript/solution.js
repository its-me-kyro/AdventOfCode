// 2018 Day 3 Part 1: No Matter How You Slice It
// Original story: https://adventofcode.com/2018/day/3
// Problem: Count overlapping fabric squares.
// Approach: Increment grid coverage for each rectangle.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const claims=text.split(/\r?\n/).map(l=>l.match(/\d+/g).map(Number)),m=new Map();for(const [id,x,y,w,h] of claims)for(let i=x;i<x+w;i++)for(let j=y;j<y+h;j++){const k=`${i},${j}`;m.set(k,(m.get(k)||0)+1);}if(PART===1)console.log([...m.values()].filter(v=>v>1).length);else{for(const [id,x,y,w,h] of claims){let ok=true;for(let i=x;i<x+w;i++)for(let j=y;j<y+h;j++)if(m.get(`${i},${j}`)!==1)ok=false;if(ok){console.log(id);break;}}}
