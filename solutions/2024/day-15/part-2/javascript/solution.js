// 2024 Day 15 Part 2: Warehouse Woes
// Original story: https://adventofcode.com/2024/day/15
// Problem: Use two-cell-wide boxes.
// Approach: For each push discover all dependent boxes, reject wall collisions, move all simultaneously.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const fs = require("node:fs");
const [map, moves] = fs.readFileSync("input.txt", "utf8").trim().split(/\r?\n\r?\n/);
const rows = map.split(/\r?\n/), stride = rows[0].length * PART;
const walls = new Set(), boxes = new Set();
let robot;
for (let y=0;y<rows.length;y++) for (let x=0;x<rows[y].length;x++) {
  const p=y*stride+x*PART, c=rows[y][x];
  if(c==="#") for(let i=0;i<PART;i++) walls.add(p+i);
  if(c==="O") boxes.add(p);
  if(c==="@") robot=p;
}
function owner(p) {
  for(let i=0;i<PART;i++) if(boxes.has(p-i)) return p-i;
  return null;
}
const direction = {"<":-1,">":1,"^":-stride,"v":stride};
for(const c of moves.replace(/\s/g,"")) {
  const delta=direction[c], target=robot+delta;
  if(walls.has(target)) continue;
  const first=owner(target);
  if(first!==null) {
    const queue=[first], moving=new Set(queue);
    let blocked=false;
    for(let k=0;k<queue.length && !blocked;k++) for(let i=0;i<PART;i++) {
      const spot=queue[k]+delta+i;
      if(walls.has(spot)){blocked=true;break;}
      const other=owner(spot);
      if(other!==null && !moving.has(other)){moving.add(other);queue.push(other);}
    }
    if(blocked) continue;
    for(const p of moving) boxes.delete(p);
    for(const p of moving) boxes.add(p+delta);
  }
  robot=target;
}
let answer=0;
for(const p of boxes) answer+=100*Math.floor(p/stride)+(p%stride);
console.log(answer);
