// 2021 Day 15 Part 2: Chiton
// Original story: https://adventofcode.com/2021/day/15
// Problem: Find risk in 5x tiled grid.
// Approach: Compute wrapped risk from base cell and tile offsets, reuse Dijkstra.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('fs');
const PART = 2;
const grid = fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/);
const h=grid.length,w=grid[0].length;
if (!w || !grid.every(row=>row.length===w && /^[1-9]+$/.test(row))) throw Error('Invalid grid');
const tiles=PART===1?1:5, H=h*tiles,W=w*tiles,N=H*W;
const q=[];
function push(x) {
  let i=q.length; q.push(x);
  while(i>0) {const p=(i-1)>>1;if(q[p][0]<=x[0])break;q[i]=q[p];i=p;}
  q[i]=x;
}
function pop() {
  const ans=q[0], x=q.pop();
  if(q.length) {
    let i=0;
    while(2*i+1<q.length) {
      let j=2*i+1;
      if(j+1<q.length && q[j+1][0]<q[j][0])j++;
      if(q[j][0]>=x[0])break;
      q[i]=q[j];i=j;
    }
    q[i]=x;
  }
  return ans;
}
const dist=new Float64Array(N).fill(Infinity);
dist[0]=0;push([0,0]);
while(q.length){
  const [c,v]=pop();
  if(c!==dist[v])continue;
  if(v===N-1){console.log(c);break;}
  const x=v%W,y=Math.floor(v/W);
  for(const [a,b] of [[x-1,y],[x+1,y],[x,y-1],[x,y+1]]){
    if(a<0||a>=W||b<0||b>=H)continue;
    const u=b*W+a;
    const p=c+(Number(grid[b%h][a%w])+Math.floor(b/h)+Math.floor(a/w)-1)%9+1;
    if(p<dist[u]){dist[u]=p;push([p,u]);}
  }
}
