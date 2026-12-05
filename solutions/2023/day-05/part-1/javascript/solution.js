// 2023 Day 5 Part 1: If You Give A Seed A Fertilizer
// Original story: https://adventofcode.com/2023/day/5
// Problem: Find minimum location from individual seeds.
// Approach: Apply first matching range translation per map stage, identity otherwise.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const text=require("node:fs").readFileSync("input.txt","utf8");
const PART=1;
const sections=text.trim().split(/\r?\n\s*\r?\n/);
let seeds=sections[0].split(':')[1].trim().split(/\s+/).map(BigInt);
const stages=sections.slice(1).map(s=>s.split(/\r?\n/).slice(1).filter(l=>l.trim()).map(l=>l.trim().split(/\s+/).map(BigInt)));
if(PART===1){
 for(const st of stages)seeds=seeds.map(x=>{for(const [d,s,n] of st)if(s<=x&&x<s+n)return d+x-s;return x;});
 console.log(seeds.reduce((a,b)=>a<b?a:b).toString());
}else{
 if(seeds.length%2)throw Error("incomplete seed range");
 let ranges=[];
 for(let i=0;i<seeds.length;i+=2)if(seeds[i+1]>0n)ranges.push([seeds[i],seeds[i]+seeds[i+1]]);
 for(const stage of stages){
  let pending=ranges, out=[];
  for(const [d,s,n] of stage){
   const rest=[];
   for(const [lo,hi] of pending){
    const l=lo>s?lo:s,r=hi<s+n?hi:s+n;
    if(l>=r){rest.push([lo,hi]);continue;}
    out.push([d+l-s,d+r-s]);
    if(lo<l)rest.push([lo,l]);
    if(r<hi)rest.push([r,hi]);
   }
   pending=rest;
  }
  ranges=[];
  for(const [lo,hi] of out.concat(pending).sort((a,b)=>a[0]<b[0]?-1:a[0]>b[0]?1:0)){
   const top=ranges.at(-1);
   if(top&&lo<=top[1]){if(top[1]<hi)top[1]=hi;}
   else ranges.push([lo,hi]);
  }
 }
 console.log(ranges.reduce((a,b)=>a[0]<b[0]?a:b)[0].toString());
}
