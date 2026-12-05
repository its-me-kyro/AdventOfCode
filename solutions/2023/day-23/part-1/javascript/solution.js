// 2023 Day 23 Part 1: A Long Walk
// Original story: https://adventofcode.com/2023/day/23
// Problem: Find longest simple hike with slopes.
// Approach: Compress degree-two corridors into weighted graph respecting slope directions; DFS simple paths.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

"use strict";
const PART = 1;
const rows = require("node:fs").readFileSync("input.txt", "utf8").trimEnd().split(/\r?\n/);
const h = rows.length, w = rows[0].length;
if (!w || rows.some(row => row.length !== w)) throw Error("expected a rectangular trail map");
const steps = [[-1,0],[0,1],[1,0],[0,-1]], n = h*w;
const adj = Array(n), forced = Array(n).fill(null), top = [], bottom = [];
const inside = (y,x) => y>=0 && y<h && x>=0 && x<w;
for (let y=0; y<h; ++y) for (let x=0; x<w; ++x) {
  if (rows[y][x] === "#") continue;
  const i=y*w+x;
  if (y===0) top.push(i);
  if (y===h-1) bottom.push(i);
  adj[i]=steps.flatMap(([dy,dx]) => inside(y+dy,x+dx) && rows[y+dy][x+dx]!=="#" ? [(y+dy)*w+x+dx] : []);
  const s="^>v<".indexOf(rows[y][x]);
  if (PART===1 && s>=0) {
    const [dy,dx]=steps[s]; forced[i]=inside(y+dy,x+dx)?(y+dy)*w+x+dx:-1;
  }
}
if (top.length!==1 || bottom.length!==1) throw Error("expected a single entrance and exit");
const [start]=top, [end]=bottom;
const vertices=Array.from({length:n},(_,i)=>i).filter(i=>adj[i] && (adj[i].length!==2 || i===start || i===end));
const id = new Map(vertices.map((v,i)=>[v,i]));
const graph=vertices.map(origin=>{
  const edges=[];
  for (const next of adj[origin]) {
    if (forced[origin]!==null && forced[origin]!==next) continue;
    let prev=origin, now=next, length=1, legal=true;
    while (!id.has(now)) {
      const [a,b]=adj[now], step=a===prev?b:a;
      if (forced[now]!==null && forced[now]!==step) { legal=false; break; }
      prev=now; now=step; ++length;
    }
    if (legal && now!==origin) edges.push([id.get(now),length]);
  }
  return edges.sort((a,b)=>b[1]-a[1]);
});
const goal=id.get(end), used=Array(graph.length).fill(false);
const stamp=Array(graph.length).fill(0); let generation=0, best=-1;
function reachable(startNode) {
  const todo=[startNode], tag=++generation; stamp[startNode]=tag;
  while(todo.length) {
    const here=todo.pop(); if(here===goal) return true;
    for(const [next] of graph[here]) if(!used[next] && stamp[next]!==tag) {
      stamp[next]=tag; todo.push(next);
    }
  }
  return false;
}
function dfs(node, distance) {
  if(node===goal) { best=Math.max(best,distance); return; }
  if(!reachable(node)) return;
  for(const [next,len] of graph[node]) if(!used[next]) {
    used[next]=true; dfs(next,distance+len); used[next]=false;
  }
}
used[id.get(start)]=true; dfs(id.get(start),0);
if (best<0) throw Error("there is no legal path");
console.log(best);
