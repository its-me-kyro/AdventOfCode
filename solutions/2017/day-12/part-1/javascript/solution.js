// 2017 Day 12 Part 1: Digital Plumber
// Original story: https://adventofcode.com/2017/day/12
// Problem: Find size of component containing zero.
// Approach: Build adjacency and BFS from zero.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require("node:fs");
const edges=new Map();
const neighbors=x=>{if(!edges.has(x))edges.set(x,new Set());return edges.get(x);};
for(const line of fs.readFileSync("input.txt","utf8").split(/\r?\n/)) {
  if(!line.trim())continue;
  const [left,right]=line.split("<->");
  const node=Number(left);
  const adjacent=neighbors(node);
  for(const name of right.split(",").filter(x=>x.trim())) {
    const dest=Number(name);
    adjacent.add(dest);
    neighbors(dest).add(node);
  }
}
const seen=new Set();
function walk(start) {
  seen.add(start);const todo=[start];
  while(todo.length)for(const n of edges.get(todo.pop()))if(!seen.has(n)){
    seen.add(n);todo.push(n);
  }
}
let count=0;
if(1===1){
  if(edges.has(0))walk(0);
  count=seen.size;
}else for(const node of edges.keys())if(!seen.has(node)){
  walk(node);count++;
}
console.log(count);
