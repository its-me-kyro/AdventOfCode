// 2022 Day 19 Part 1: Not Enough Minerals
// Original story: https://adventofcode.com/2022/day/19
// Problem: Sum blueprint quality at 24 minutes.
// Approach: DFS resource/robot states with capped resources, optimistic geode bounds and memoization.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs');
const args=process.argv.slice(2),ix=args.indexOf('--minutes');
const minutes=ix<0?(1===1?24:32):Number(args[ix+1]);
function solve(cost){
  const caps=[0,1,2].map(j=>Math.max(...cost.map(r=>r[j])));
  const memo=new Map();
  function search(t,stock,robots) {
    if(t<=1) return t*robots[3];
    stock=stock.map((v,j)=>Math.min(v,caps[j]*t-robots[j]*(t-1)));
    const key=t+':'+stock.join(',')+':'+robots.join(',');
    if(memo.has(key)) return memo.get(key);
    let best=t*robots[3];
    for(let i=3;i>=0;i--) {
      if(i<3 && robots[i]>=caps[i]) continue;
      let wait=0;
      for(let j=0;j<3;j++) if(cost[i][j]>stock[j]) {
        if(!robots[j]) {wait=Infinity;break;}
        wait=Math.max(wait,Math.ceil((cost[i][j]-stock[j])/robots[j]));
      }
      const d=wait+1,n=t-d;
      if(d>=t) continue;
      const rates=robots.slice();rates[i]++;
      const base=robots[3]*d;
      if(base+rates[3]*n+n*(n-1)/2<=best) continue;
      const next=stock.map((v,j)=>v+d*robots[j]-cost[i][j]);
      best=Math.max(best,base+search(n,next,rates));
    }
    memo.set(key,best);return best;
  }
  return search(minutes,[0,0,0],[1,0,0,0]);
}
let ans=1===1?0:1, count=0;
for(const line of fs.readFileSync('input.txt','utf8').split(/\r?\n/).filter(x=>x.trim())) {
  if(1===2 && count===3) break;
  const [id,a,b,c,d,e,f]=line.match(/\d+/g).map(Number);
  const val=solve([[a,0,0],[b,0,0],[c,d,0],[e,0,f]]);
  if(1===1) ans+=id*val;else ans*=val;
  count++;
}
console.log(ans);
