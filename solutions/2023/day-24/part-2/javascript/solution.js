// 2023 Day 24 Part 2: Never Tell Me The Odds
// Original story: https://adventofcode.com/2023/day/24
// Problem: Find rock trajectory intersecting all hailstones.
// Approach: Subtract cross-product equations for pairs to linearize six unknowns; solve exactly and verify all times.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

"use strict";
const fs=require("node:fs"), PART=2;
let min=200000000000000n, max=400000000000000n;
for(let i=2;i<process.argv.length;i+=2){
  const flag=process.argv[i], value=process.argv[i+1];
  if(!/^[+-]?\d+$/.test(value??""))throw Error("invalid bound");
  if(flag==="--min")min=BigInt(value); else if(flag==="--max")max=BigInt(value); else throw Error("unexpected option");
}
if(min>max)throw Error("test bounds are reversed");
const hail=fs.readFileSync("input.txt","utf8").split(/\r?\n/).filter(s=>s.trim()).map(row=>{
  const x=(row.match(/[+-]?\d+/g)??[]).map(BigInt);
  if(x.length!==6)throw Error("expected a position and velocity");
  return [x.slice(0,3),x.slice(3)];
});
const cross=(a,b)=>[a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]];
function count(){
  let answer=0;
  for(let i=0;i<hail.length;++i)for(let j=0;j<i;++j){
    const [p,u]=hail[i],[q,v]=hail[j];
    let den=u[0]*v[1]-u[1]*v[0];if(!den)continue;
    const dx=q[0]-p[0],dy=q[1]-p[1];
    let a=dx*v[1]-dy*v[0],b=dx*u[1]-dy*u[0];
    if(den<0n){den=-den;a=-a;b=-b;} if(a<0n||b<0n)continue;
    const x=p[0]*den+u[0]*a,y=p[1]*den+u[1]*a;
    if(min*den<=x && x<=max*den && min*den<=y && y<=max*den)++answer;
  }
  return answer;
}
function solve(){
  if(hail.length<3)throw Error("not enough hailstones");
  const [p,u]=hail[0],init=cross(p,u),basis=Array(6).fill(null);
  let rank=0;
  for(const [q,v] of hail.slice(1)){
    const [dx,dy,dz]=q.map((x,i)=>x-p[i]),[a,b,c]=v.map((x,i)=>x-u[i]);
    const rhs=cross(q,v).map((x,i)=>x-init[i]);
    for(let row of [[0n,c,-b,0n,-dz,dy,rhs[0]],[-c,0n,a,dz,0n,-dx,rhs[1]],[b,-a,0n,-dy,dx,0n,rhs[2]]]){
      let inserted=false;
      for(let i=0;i<6;++i){
        if(!row[i])continue;
        if(basis[i]===null){basis[i]=row;++rank;inserted=true;break;}
        const base=basis[i],x=row[i],y=base[i];
        row=row.map((t,j)=>j<=i?0n:t*y-base[j]*x);
      }
      if(!inserted&&row[6])throw Error("inconsistent hailstones");
    }
    if(rank===6)break;
  }
  if(rank!==6)throw Error("hailstones do not determine a unique rock");
  const nums=Array(6).fill(0n);let den=1n;
  for(let i=5;i>=0;--i){
    const row=basis[i];let x=row[6]*den;
    for(let j=i+1;j<6;++j)x-=row[j]*nums[j];
    for(let j=i+1;j<6;++j)nums[j]*=row[i];
    nums[i]=x;den*=row[i];
  }
  for(const [pos,vel] of hail){
    const dp=pos.map((x,i)=>x*den-nums[i]),dv=vel.map((x,i)=>nums[i+3]-x*den);
    const j=dv.findIndex(x=>x!==0n);
    if(j<0 ? dp.some(Boolean) : dp[j]*dv[j]<0n || dp.some((x,i)=>x*dv[j]!==dp[j]*dv[i]))
      throw Error("rock does not collide with every hailstone in the future");
  }
  const sum=nums[0]+nums[1]+nums[2];
  if(sum%den)throw Error("non-integer rock position sum");
  return (sum/den).toString();
}
console.log(PART===1?count():solve());
