// 2017 Day 13 Part 2: Packet Scanners
// Original story: https://adventofcode.com/2017/day/13
// Problem: Find smallest safe delay.
// Approach: Test delay against modular forbidden residues; accelerate with residue sieving if needed.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require("node:fs");
const layers=fs.readFileSync("input.txt","utf8").split(/\r?\n/).filter(s=>s.trim()).map(s=>s.split(":").map(BigInt));
function gcd(a,b) {while(b){[a,b]=[b,a%b];}return a;}
const lcm=(a,b)=>a/gcd(a,b)*b;
function smallestSafeDelay(){
  const constraints=new Map();
  for(const [depth,range] of layers) {
    if(range===1n)return -1n;
    const period=2n*(range-1n);
    const bad=(period-depth%period)%period;
    if(!constraints.has(period))constraints.set(period,new Set());
    constraints.get(period).add(bad);
  }
  const sorted=[...constraints].sort(([a],[b])=>a<b?-1:a>b?1:0);
  let wheel=1n,residues=[0];
  const other=[];
  for(const [period,bad] of sorted) {
    if(BigInt(bad.size)===period)return -1n;
    const step=lcm(period,wheel);
    if(step>1000000n){other.push([period,bad]);continue;}
    const p=Number(period),forbidden=new Set([...bad].map(Number)),next=[];
    for(let base=0;base<Number(step);base+=Number(wheel))for(const r of residues)
      if(!forbidden.has((base+r)%p))next.push(base+r);
    if(next.length===0)return -1n;
    wheel=step;residues=next;
  }
  const repeat=other.reduce((a,[p])=>lcm(a,p),wheel);
  for(let base=0n;base<repeat;base+=wheel)for(const r of residues){
    const d=base+BigInt(r);
    if(other.every(([p,bad])=>!bad.has(d%p)))return d;
  }
  return -1n;
}
let result=0n;
if(2===1){
  for(const [d,r] of layers)if(r===1n||d%(2n*(r-1n))===0n)result+=d*r;
}else result=smallestSafeDelay();
console.log(result.toString());
