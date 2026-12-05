// 2019 Day 18 Part 1: Many-Worlds Interpretation
// Original story: https://adventofcode.com/2019/day/18
// Problem: Find shortest route collecting all keys.
// Approach: Precompute reachable key paths with door requirements, Dijkstra on positions and key bitmask.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const fs = require('node:fs');
const rows = fs.readFileSync('input.txt','utf8').replace(/\r/g,'').trimEnd().split('\n');
const w = 2 + Math.max(...rows.map(s=>s.length)), grid = Array(w*(rows.length+2)).fill('#');
let starts=[];
for(let y=0;y<rows.length;y++) for(let x=0;x<rows[y].length;x++){
  const p=(y+1)*w+x+1;
  grid[p]=rows[y][x];
  if(grid[p]==='@') starts.push(p);
}
if(PART===2 && starts.length===1){
  const p=starts[0];
  for(const d of [0,-1,1,-w,w]) grid[p+d]='#';
  starts=[p-w-1,p-w+1,p+w-1,p+w+1];
  for(const q of starts) grid[q]='@';
}
if(starts.length!==(PART===1?1:4)) throw new Error('Unexpected entrance count');
const bit=c=>1<<(c.charCodeAt(0)-97), lower=c=>c>='a'&&c<='z', upper=c=>c>='A'&&c<='Z';
let target=0;
for(const c of grid) if(lower(c)) target|=bit(c);
const cache=new Map(), deltas=[1,-1,w,-w];
function reachable(p,keys){
  const id=p+'|'+keys;
  if(cache.has(id)) return cache.get(id);
  const todo=[[p,0]], seen=new Set([p]), result=[];
  for(let i=0;i<todo.length;i++){
    const [q,d]=todo[i];
    for(const delta of deltas){
      const n=q+delta,c=grid[n];
      if(c===undefined || c==='#'||c===' '||seen.has(n)||(upper(c)&&!(keys&bit(c.toLowerCase())))) continue;
      seen.add(n);
      if(lower(c)&&!(keys&bit(c))) result.push([n,bit(c),d+1]);
      else todo.push([n,d+1]);
    }
  }
  cache.set(id,result);return result;
}
class Heap {
  a=[];
  push(v){let i=this.a.length;this.a.push(v);while(i){const p=(i-1)>>1;if(this.a[p][0]<=v[0])break;this.a[i]=this.a[p];i=p;}this.a[i]=v;}
  pop(){const result=this.a[0], tail=this.a.pop();if(!this.a.length)return result;let i=0;
    while(2*i+1<this.a.length){let j=2*i+1;if(j+1<this.a.length&&this.a[j+1][0]<this.a[j][0])j++;if(this.a[j][0]>=tail[0])break;this.a[i]=this.a[j];i=j;}this.a[i]=tail;return result;}
}
const id=(p,k)=>p.join(',')+'|'+k, heap=new Heap(), best=new Map([[id(starts,0),0]]);
heap.push([0,starts,0]);
let answer=-1;
while(heap.a.length){
  const [d,robots,k]=heap.pop();
  if(best.get(id(robots,k))!==d) continue;
  if(k===target){answer=d;break;}
  for(let i=0;i<robots.length;i++) for(const [p,b,step] of reachable(robots[i],k)){
    const next=robots.slice();next[i]=p;next.sort((x,y)=>x-y);
    const j=id(next,k|b), cost=d+step;
    if(cost<(best.get(j)??Infinity)){best.set(j,cost);heap.push([cost,next,k|b]);}
  }
}
console.log(answer);
