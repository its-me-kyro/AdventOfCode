// 2019 Day 20 Part 2: Donut Maze
// Original story: https://adventofcode.com/2019/day/20
// Problem: Use recursive levels.
// Approach: BFS on position and level; inner increases, outer decreases, AA/ZZ only at zero.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const rows=require('node:fs').readFileSync('input.txt','utf8').replace(/\r/g,'').trimEnd().split('\n');
const w=Math.max(...rows.map(s=>s.length))+2,h=rows.length+2,g=Array(w*h).fill(' ');
for(let y=0;y<rows.length;y++) for(let x=0;x<rows[y].length;x++) g[(y+1)*w+x+1]=rows[y][x];
const delta=[1,-1,w,-w],outside=new Set([0]),q=[0];
for(let i=0;i<q.length;i++){
  let p=q[i];
  for(const n of [p%w<w-1?p+1:-1,p%w>0?p-1:-1,p+w,p-w]){
    if(g[n]===' '&&!outside.has(n)){outside.add(n);q.push(n);}
  }
}
const labels=new Map(),upper=c=>c>='A'&&c<='Z';
for(let p=0;p<g.length;p++)if(g[p]==='.'){
  for(const dx of delta){
    const a=g[p+dx],b=g[p+2*dx];
    if(upper(a)&&upper(b)){
      const name=dx>0?a+b:b+a;
      if(!labels.has(name))labels.set(name,[]);
      labels.get(name).push([p,outside.has(p+3*dx)]);
    }
  }
}
const start=labels.get('AA')[0][0],end=labels.get('ZZ')[0][0];
labels.delete('AA');labels.delete('ZZ');
const portals=new Map();
for(const entries of labels.values()){
  if(entries.length!==2)throw new Error('Unpaired portal');
  const [[a,u],[b,v]]=entries;
  portals.set(a,[b,u?-1:1]);portals.set(b,[a,v?-1:1]);
}
// Repeated entry/exit control-state pairs allow excising nested levels.
const limit=PART===2?portals.size**2:0;
const queue=[[start,0,0]],seen=new Set([start]);let answer=-1;
for(let i=0;i<queue.length;i++){
  const [p,k,d]=queue[i];
  if(p===end&&k===0){answer=d;break;}
  const states=delta.map(n=>[p+n,k]);
  if(portals.has(p)){const [n,m]=portals.get(p);states.push([n,k+(PART===2?m:0)]);}
  for(const [n,m] of states){
    const id=m*g.length+n;
    if(m<0||m>limit||g[n]!=='.'||(m>0&&(n===start||n===end))||seen.has(id))continue;
    seen.add(id);queue.push([n,m,d+1]);
  }
}
console.log(answer);
