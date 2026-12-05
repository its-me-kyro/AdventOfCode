// 2020 Day 23 Part 1: Crab Cups
// Original story: https://adventofcode.com/2020/day/23
// Problem: Find labels clockwise after cup one after 100 moves.
// Approach: Maintain circular successor array and splice three removed cups after destination.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const a=[...text].map(Number),size=PART===1?a.length:1000000,moves=PART===1?100:10000000,next=new Uint32Array(size+1);let prev=a[0];for(const x of a.slice(1)){next[prev]=x;prev=x;}for(let x=Math.max(...a)+1;x<=size;x++){next[prev]=x;prev=x;}next[prev]=a[0];let cur=a[0];for(let t=0;t<moves;t++){const x=next[cur],y=next[x],z=next[y];next[cur]=next[z];let d=cur-1||size;while(d===x||d===y||d===z)d=d-1||size;next[z]=next[d];next[d]=x;cur=next[cur];}if(PART===1){let out='';for(let i=next[1];i!==1;i=next[i])out+=i;console.log(out);}else console.log((BigInt(next[1])*BigInt(next[next[1]])).toString());
