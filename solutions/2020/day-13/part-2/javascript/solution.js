// 2020 Day 13 Part 2: Shuttle Search
// Original story: https://adventofcode.com/2020/day/13
// Problem: Find timestamp meeting offset congruences.
// Approach: Incrementally combine t=-offset mod bus using CRT and LCM.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const [a,b]=text.split(/\r?\n/),t=BigInt(a),buses=b.split(',').flatMap((s,i)=>s==='x'?[]:[[BigInt(i),BigInt(s)]]);const mod=(a,b)=>(a%b+b)%b;function gcd(a,b){while(b)[a,b]=[b,a%b];return a;}if(PART===1){let best=null,ans=0n;for(const [,id] of buses){const w=mod(-t,id);if(best===null||w<best){best=w;ans=w*id;}}console.log(ans.toString());}else{let x=0n,step=1n;for(const [i,id] of buses){const g=gcd(step,id);if((x+i)%g)throw Error('inconsistent schedule');while((x+i)%id)x+=step;step=step/g*id;}console.log(x.toString());}
