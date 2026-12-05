// 2022 Day 15 Part 1: Beacon Exclusion Zone
// Original story: https://adventofcode.com/2022/day/15
// Problem: Count covered positions on target row excluding known beacons.
// Approach: Intersect each Manhattan diamond with row, merge intervals and subtract known beacon positions.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('node:fs');
const argv = process.argv.slice(2);
const option = (name, fallback) => argv.includes(name) ? Number(argv[argv.indexOf(name)+1]) : fallback;
const row=option('--row',2000000), limit=option('--limit',4000000);
const sensors=fs.readFileSync('input.txt','utf8').split(/\r?\n/).filter(s=>s.trim()).map(s=>{
  const [x,y,bx,by]=s.match(/-?\d+/g).map(Number);
  return [x,y,Math.abs(x-bx)+Math.abs(y-by),bx,by];
});
function intervals(y) {
  const ranges=[];
  for(const [x,sy,r] of sensors) {
    const h=r-Math.abs(sy-y);
    if(h>=0) ranges.push([x-h,x+h]);
  }
  return ranges.sort((a,b)=>a[0]-b[0]);
}
function solve() {
  if(1===1) {
    const merged=[];
    for(const [l,r] of intervals(row)) {
      const last=merged.at(-1);
      if(last && l<=last[1]+1) last[1]=Math.max(last[1],r);
      else merged.push([l,r]);
    }
    let sum=merged.reduce((a,[l,r])=>a+r-l+1,0);
    for(const x of new Set(sensors.filter(s=>s[4]===row).map(s=>s[3])))
      if(merged.some(([l,r])=>l<=x&&x<=r)) sum--;
    return sum;
  }
  for(let y=0;y<=limit;) {
    let end=null, slack=limit;
    for(const [l,r] of intervals(y)) {
      if(r<0 || end!==null && r<=end) continue;
      if(end===null) {
        if(l>0) break;
        slack=Math.min(slack,-l);
      } else {
        if(l>end+1) break;
        slack=Math.min(slack,Math.floor((end+1-l)/2));
      }
      end=r;
      if(r>=limit) break;
    }
    const x=end===null?0:end+1;
    if(x<=limit) return BigInt(x)*4000000n+BigInt(y);
    // A covering chain remains valid while its joins and boundaries overlap.
    y+=Math.min(slack,end-limit)+1;
  }
  throw Error("no uncovered point");
}
console.log(String(solve()));
