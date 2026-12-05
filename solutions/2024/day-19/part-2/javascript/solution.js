// 2024 Day 19 Part 2: Linen Layout
// Original story: https://adventofcode.com/2024/day/19
// Problem: Count all possible constructions.
// Approach: Sum DP counts for each matching prefix rather than Boolean reachability.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const fs=require("node:fs");
const [header, designs]=fs.readFileSync("input.txt","utf8").split(/\r?\n\r?\n/);
const patterns=new Set(header.split(",").map(x=>x.trim())), trie=new Map(), STOP=Symbol();
if(patterns.has(""))throw Error("empty pattern");
for(const p of patterns){
  let node=trie;
  for(const c of p){
    if(!node.has(c))node.set(c,new Map());
    node=node.get(c);
  }
  node.set(STOP,true);
}
let answer=0n;
for(const line of designs.split(/\r?\n/)){
  const s=line.trim();if(!s)continue;
  const way=Array(s.length+1).fill(0n);way[0]=1n;
  for(let i=0;i<s.length;i++)if(way[i]){
    let node=trie;
    for(let j=i;j<s.length;j++){
      node=node.get(s[j]);if(!node)break;
      if(node.has(STOP))way[j+1]+=way[i];
    }
  }
  answer+=PART===1?(way[s.length]?1n:0n):way[s.length];
}
console.log(String(answer));
