// 2022 Day 17 Part 2: Pyroclastic Flow
// Original story: https://adventofcode.com/2022/day/17
// Problem: Find height after trillion rocks.
// Approach: Detect cycle of shape index, jet index and canonical reachable top contour; skip repeated periods.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs');
const args=process.argv.slice(2), idx=args.indexOf('--rocks');
const limit=idx<0 ? (2===1?2022n:1000000000000n) : BigInt(args[idx+1]);
const jets=fs.readFileSync('input.txt','utf8').trim();
if(!/^[<>]+$/.test(jets)) throw Error('invalid jet pattern');
const shapes=[[[0,0],[1,0],[2,0],[3,0]],[[1,0],[0,1],[1,1],[2,1],[1,2]],
  [[0,0],[1,0],[2,0],[2,1],[2,2]],[[0,0],[0,1],[0,2],[0,3]],[[0,0],[1,0],[0,1],[1,1]]];
const rows=[127], minima=[], seen=new Map();
let top=0, jet=0, rock=0n, added=0n, window=48, skipped=false;
while(rock<limit) {
  if(!skipped && top>=window) {
    const key=String(rock%5n)+':'+jet+':'+rows.slice(top-window+1,top+1).join(',');
    if(seen.has(key)) {
      const [old,height,start]=seen.get(key);
      let low=Infinity;
      for(let j=start;j<minima.length;j++) low=Math.min(low,minima[j]);
      // Reproduce the period only when the recorded transition accessed
      // nothing below the repeated slice at the beginning of the period.
      if(low>height-window) {
        const period=rock-old, rounds=(limit-rock)/period;
        if(rounds) {
          added+=rounds*BigInt(top-height);
          rock+=rounds*period;
          skipped=true;
          if(rock===limit) break;
        }
      } else {
        window=Math.max(2*window,height-low+1);
        seen.clear();
      }
    }
    if(!skipped) seen.set(key,[rock,top,minima.length]);
  }
  const shape=shapes[Number(rock%5n)];
  let x=2,y=top+4,low=y;
  function free(a,b) {
    low=Math.min(low,b);
    return shape.every(([dx,dy])=>a+dx>=0&&a+dx<7&&b+dy>0&&!((rows[b+dy]??0)&(1<<(a+dx))));
  }
  for(;;) {
    const dx=jets[jet]==='>'?1:-1;
    jet=(jet+1)%jets.length;
    if(free(x+dx,y)) x+=dx;
    if(free(x,y-1)) y--; else break;
  }
  for(const [dx,dy] of shape) {
    const h=y+dy;
    while(rows.length<=h)rows.push(0);
    rows[h]|=1<<(x+dx);
    top=Math.max(top,h);
  }
  minima.push(low);
  rock++;
}
console.log(String(BigInt(top)+added));
