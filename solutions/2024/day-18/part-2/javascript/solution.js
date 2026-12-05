// 2024 Day 18 Part 2: RAM Run
// Original story: https://adventofcode.com/2024/day/18
// Problem: Find first byte disconnecting target.
// Approach: Binary search monotone reachable prefix length using BFS or reverse union-find.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const fs=require("node:fs");
let n=71, count=1024;
for(let i=2;i<process.argv.length;i+=2) {
  const key=process.argv[i], value=Number(process.argv[i+1]);
  if(key==="--size")n=value;
  else if(key==="--bytes")count=value;
  else throw Error("unknown argument");
}
if(!Number.isSafeInteger(n)||n<1||!Number.isSafeInteger(count)||count<0)throw Error("invalid arguments");
const points=fs.readFileSync("input.txt","utf8").split(/\r?\n/).filter(x=>x.trim()).map(s=>{
  if(!/^\s*\d+\s*,\s*\d+\s*$/.test(s))throw Error("invalid byte");
  const [x,y]=s.split(",").map(Number);
  if(x<0||y<0||x>=n||y>=n)throw Error("byte outside grid");
  return [x,y];
});
function shortest(k) {
  const visited=new Uint8Array(n*n), goal=n*n-1;
  for(let i=0;i<Math.min(k,points.length);i++){const [x,y]=points[i];visited[y*n+x]=1;}
  if(visited[0]||visited[goal])return -1;
  const q=new Int32Array(n*n);q[0]=0;visited[0]=1;
  let head=0,tail=1,d=0;
  const append=(p)=>{if(!visited[p]){visited[p]=1;q[tail++]=p;}};
  while(head<tail){
    const stop=tail;
    while(head<stop){
      const p=q[head++];if(p===goal)return d;
      const x=p%n;
      if(x>0)append(p-1);if(x+1<n)append(p+1);
      if(p>=n)append(p-n);if(p+n<=goal)append(p+n);
    }
    d++;
  }
  return -1;
}
if(PART===1) console.log(shortest(count));
else if(shortest(points.length)!==-1) console.log("none");
else {
  let lo=0,hi=points.length;
  while(hi-lo>1){const mid=Math.floor((lo+hi)/2);if(shortest(mid)===-1)hi=mid;else lo=mid;}
  console.log(points[hi-1].join(","));
}
