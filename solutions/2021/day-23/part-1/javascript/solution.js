// 2021 Day 23 Part 1: Amphipod
// Original story: https://adventofcode.com/2021/day/23
// Problem: Find minimum energy to organize rooms.
// Approach: Dijkstra on hallway and rooms; generate legal moves and cost distance*type weight.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('fs');
const PART=1, lines=fs.readFileSync('input.txt','utf8').split(/\r?\n/);
const hall=lines.map(x=>x.match(/^\s*#([.A-D]{11})#\s*$/)).find(Boolean)?.[1] ?? '.'.repeat(11);
const rows=lines.map(x=>x.match(/[.A-D]/g)||[]).filter(x=>x.length===4);
if(PART===2 && rows.length===2)rows.splice(1,0,[...'DCBA'],[...'DBAC']);
const n=rows.length;if(n!==2&&n!==4)throw Error('invalid room depth');
const letters='ABCD', door=[2,4,6,8], stops=[0,1,3,5,7,9,10], energy=[1,10,100,1000];
const start=hall+door.map((_,i)=>rows.map(r=>r[i]).join('')).join('');
const goal='.'.repeat(11)+[...letters].map(c=>c.repeat(n)).join('');
function corridor(s,a,b) {
 const d=a<b?1:-1;for(let j=a+d;j!==b+d;j+=d)if(s[j]!=='.')return false;return true;
}
function swap(s,a,b){const t=[...s];[t[a],t[b]]=[t[b],t[a]];return t.join('');}
function* moves(s) {
 const rooms=door.map((_,i)=>s.slice(11+i*n,11+(i+1)*n));
 const slot=(i,c)=>[...rooms[i]].every(x=>x==='.'||x===c)?rooms[i].lastIndexOf('.'):-1;
 for(const j of stops) {
  const c=s[j];if(c==='.')continue;
  const i=letters.indexOf(c), k=slot(i,c);
  if(k>=0 && corridor(s,j,door[i]))yield [(Math.abs(j-door[i])+k+1)*energy[i],swap(s,j,11+i*n+k)];
 }
 for(let i=0;i<4;i++) {
  const r=rooms[i],k=r.search(/[A-D]/);if(k<0)continue;
  const c=r[k],t=letters.indexOf(c),a=11+i*n+k;
  if(t===i&&[...r.slice(k)].every(x=>x===c))continue;
  const z=slot(t,c);
  if(t!==i&&z>=0&&corridor(s,door[i],door[t]))
   yield [(k+z+2+Math.abs(door[i]-door[t]))*energy[t],swap(s,a,11+t*n+z)];
  for(const j of stops)if(corridor(s,door[i],j))
   yield [(k+1+Math.abs(j-door[i]))*energy[t],swap(s,a,j)];
 }
}
const heap=[];
function push(x){let i=heap.length;heap.push(x);while(i>0){const p=Math.floor((i-1)/2);if(heap[p][0]<=x[0])break;heap[i]=heap[p];i=p;}heap[i]=x;}
function pop(){const result=heap[0],tail=heap.pop();if(heap.length){let i=0;while(2*i+1<heap.length){let c=2*i+1;if(c+1<heap.length&&heap[c+1][0]<heap[c][0])c++;if(heap[c][0]>=tail[0])break;heap[i]=heap[c];i=c;}heap[i]=tail;}return result;}
const best=new Map([[start,0]]);push([0,start]);
function solve(){
 while(heap.length){const [cost,s]=pop();if(best.get(s)!==cost)continue;if(s===goal)return cost;
 for(const [step,t] of moves(s)){const v=cost+step;if(v<(best.get(t)??Infinity)){best.set(t,v);push([v,t]);}}}
 throw Error('burrow cannot be organized');
}
console.log(solve());
