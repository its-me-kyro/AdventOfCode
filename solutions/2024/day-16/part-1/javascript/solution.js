// 2024 Day 16 Part 1: Reindeer Maze
// Original story: https://adventofcode.com/2024/day/16
// Problem: Find minimum score with turn cost 1000 and move cost one.
// Approach: Dijkstra over position and heading starting east, separate rotation and forward edges.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const fs=require("node:fs");
const rows=fs.readFileSync("input.txt","utf8").trim().split(/\r?\n/);
const width=rows[0].length, data=rows.join("");
const start=data.indexOf("S"), end=data.indexOf("E");
const shift=[1,width,-1,-width];
const targets=Array.from({length:4},(_,d)=>4*end+d);
class Heap {
  a=[];
  push(item) {
    const a=this.a; let i=a.length; a.push(item);
    while(i>0){const p=(i-1)>>1;if(a[p][0]<=item[0])break;a[i]=a[p];i=p;}
    a[i]=item;
  }
  pop() {
    const a=this.a, root=a[0], item=a.pop();
    if(a.length){let i=0;for(;;){let j=i*2+1;if(j>=a.length)break;if(j+1<a.length&&a[j+1][0]<a[j][0])j++;
      if(a[j][0]>=item[0])break;a[i]=a[j];i=j;}a[i]=item;}
    return root;
  }
}
function distances(sources,reverse=false) {
  const d=new Float64Array(data.length*4).fill(Infinity), q=new Heap();
  for(const s of sources){d[s]=0;q.push([0,s]);}
  const add=(v,c)=>{if(c<d[v]){d[v]=c;q.push([c,v]);}};
  while(q.a.length){
    const [c,s]=q.pop();if(c!==d[s])continue;
    const face=s%4,p=(s-face)/4, delta=shift[face]*(reverse?-1:1), next=p+delta;
    add(p*4+(face+1)%4,c+1000);add(p*4+(face+3)%4,c+1000);
    if(data[next]&&data[next]!=="#"&&(face%2!==0||Math.floor(next/width)===Math.floor(p/width)))add(next*4+face,c+1);
  }
  return d;
}
const ahead=distances([4*start]),best=Math.min(...targets.map(t=>ahead[t]));
if(!Number.isFinite(best)) console.log(PART===1?-1:0);
else if(PART===1) console.log(best);
else {
  const back=distances(targets,true),tiles=new Set();
  for(let s=0;s<ahead.length;s++)if(ahead[s]+back[s]===best)tiles.add(Math.floor(s/4));
  console.log(tiles.size);
}
