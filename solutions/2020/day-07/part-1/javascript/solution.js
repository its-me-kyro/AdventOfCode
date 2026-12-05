// 2020 Day 7 Part 1: Handy Haversacks
// Original story: https://adventofcode.com/2020/day/7
// Problem: Count bag colors eventually containing shiny gold.
// Approach: Reverse edges and BFS from target.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const rules=new Map();for(const l of text.split(/\r?\n/)){const [p,c]=l.split(' bags contain ');rules.set(p,[...c.matchAll(/(\d+) (.+?) bags?/g)].map(m=>[Number(m[1]),m[2]]));}const memo=new Map();function f(c){if(memo.has(c))return memo.get(c);const r=rules.get(c)||[];const v=PART===1?r.some(([n,k])=>k==='shiny gold'||f(k)):r.reduce((s,[n,k])=>s+BigInt(n)*(1n+f(k)),0n);memo.set(c,v);return v;}console.log(PART===1?[...rules.keys()].filter(f).length:f('shiny gold').toString());
