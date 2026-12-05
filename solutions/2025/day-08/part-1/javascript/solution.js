// 2025 Day 8 Part 1: Playground
// Original story: https://adventofcode.com/2025/day/8
// Problem: Connect nearest junction-box pairs and multiply three largest circuit sizes.
// Approach: Sort all pairwise squared Euclidean distances, process first required number of pairs using union-find (including redundant pairs).
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("fs");
const PART = 1;
const text = fs.readFileSync("input.txt", "utf8").replace(/\r/g, "");
const p=text.trim().split('\n').filter(Boolean).map(s=>s.split(',').map(Number)),n=p.length;const k=process.argv.indexOf('--pairs'),limit=k<0?1000:Number(process.argv[k+1]);let edges=[];for(let i=0;i<n;i++)for(let j=i+1;j<n;j++){let d=p[i].reduce((s,x,c)=>s+(x-p[j][c])**2,0);edges.push([d,i,j]);}edges.sort((a,b)=>a[0]-b[0]||a[1]-b[1]||a[2]-b[2]);const parent=Array.from({length:n},(_,i)=>i),size=Array(n).fill(1);let remaining=n;function find(x){while(parent[x]!==x){parent[x]=parent[parent[x]];x=parent[x];}return x;}
for(let k=0;k<edges.length&&(PART===2||k<limit);k++){let [_,i,j]=edges[k],a=find(i),b=find(j);if(a===b)continue;if(size[a]<size[b])[a,b]=[b,a];parent[b]=a;size[a]+=size[b];remaining--;if(PART===2&&remaining===1){console.log((BigInt(p[i][0])*BigInt(p[j][0])).toString());break;}}
if(PART===1)console.log(size.filter((_,i)=>parent[i]===i).sort((a,b)=>b-a).slice(0,3).reduce((a,b)=>a*b,1));
