// 2022 Day 24 Part 1: Blizzard Basin
// Original story: https://adventofcode.com/2022/day/24
// Problem: Find earliest arrival through moving hazards.
// Approach: Precompute blocked sets modulo lcm(interior width,height); BFS on location and time phase including wait.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART=1;
const fs=require('node:fs'),g=fs.readFileSync('input.txt','utf8').trimEnd().split(/\r?\n/);
const h=g.length-2,w=g[0].length-2;
if(Math.min(h,w)<1||g.some(s=>s.length!==w+2))throw Error('invalid valley');
const start=[-1,g[0].indexOf('.')-1],end=[h,g.at(-1).indexOf('.')-1];
function gcd(a,b){return b?gcd(b,a%b):a;}
const period=h*w/gcd(h,w), mod=(v,n)=>((v%n)+n)%n;
function trip(a,b,t){
 const q=[[...a,t]], seen=new Set([[...a,t%period].join(',')]);
 for(let head=0;head<q.length;head++){
  const [r,c,prev]=q[head],t=prev+1;
  for(const [dr,dc] of [[0,0],[1,0],[-1,0],[0,1],[0,-1]]){
   const x=r+dr,y=c+dc;
   if(x===b[0]&&y===b[1])return t;
   if(x!==a[0]||y!==a[1]){
    if(x<0||x>=h||y<0||y>=w)continue;
    if(g[x+1][mod(y-t,w)+1]==='>'||g[x+1][mod(y+t,w)+1]==='<'||g[mod(x-t,h)+1][y+1]==='v'||g[mod(x+t,h)+1][y+1]==='^')continue;
   }
   const k=[x,y,t%period].join(',');if(!seen.has(k)){seen.add(k);q.push([x,y,t]);}
  }
 }
 throw Error('no route');
}
const t=trip(start,end,0);console.log(PART===1?t:trip(start,end,trip(end,start,t)));
