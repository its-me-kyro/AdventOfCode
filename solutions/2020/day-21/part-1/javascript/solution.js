// 2020 Day 21 Part 1: Allergen Assessment
// Original story: https://adventofcode.com/2020/day/21
// Problem: Count safe ingredient occurrences.
// Approach: Intersect ingredient sets across foods naming each allergen; exclude union of candidates.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const count=new Map(),cand=new Map();for(const l of text.split(/\r?\n/)){const [a,b]=l.slice(0,-1).split(' (contains '),food=a.split(' ');for(const i of food)count.set(i,(count.get(i)||0)+1);for(const k of b.split(', '))cand.set(k,new Set(food.filter(i=>!cand.has(k)||cand.get(k).has(i))));}if(PART===1){const danger=new Set([...cand.values()].flatMap(s=>[...s]));console.log([...count].filter(([i])=>!danger.has(i)).reduce((a,[i,n])=>a+n,0));}else{const keys=[...cand.keys()].sort(),used=new Set(),out=[];function match(k){if(k===keys.length)return true;for(const i of cand.get(keys[k]))if(!used.has(i)){used.add(i);out[k]=i;if(match(k+1))return true;used.delete(i);}return false;}if(!match(0))throw Error('no allergen match');console.log(out.join(','));}
