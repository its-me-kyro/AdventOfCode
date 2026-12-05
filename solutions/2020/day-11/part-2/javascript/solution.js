// 2020 Day 11 Part 2: Seating System
// Original story: https://adventofcode.com/2020/day/11
// Problem: Use first visible seat in each direction, threshold five.
// Approach: Precompute visible-neighbor lists and iterate until stable.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
let a=text.split(/\r?\n/).map(s=>[...s]);const h=a.length,w=a[0].length,limit=PART===1?4:5;while(true){let b=a.map(r=>r.slice()),changed=false;for(let y=0;y<h;y++)for(let x=0;x<w;x++){if(a[y][x]==='.')continue;let n=0;for(let dy=-1;dy<=1;dy++)for(let dx=-1;dx<=1;dx++){if(!dx&&!dy)continue;let i=x+dx,j=y+dy;while(i>=0&&i<w&&j>=0&&j<h){if(a[j][i]!==' '&&a[j][i]!=='.'){n+=a[j][i]==='#';break;}if(PART===1)break;i+=dx;j+=dy;}}b[y][x]=a[y][x]==='L'&&n===0?'#':a[y][x]==='#'&&n>=limit?'L':a[y][x];changed||=b[y][x]!==a[y][x];}a=b;if(!changed)break;}console.log(a.flat().filter(c=>c==='#').length);
