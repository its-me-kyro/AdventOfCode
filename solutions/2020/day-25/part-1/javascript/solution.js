// 2020 Day 25 Part 1: Combo Breaker
// Original story: https://adventofcode.com/2020/day/25
// Problem: Derive shared encryption key.
// Approach: Find discrete logarithm of public key base seven mod 20201227, then modular exponentiate other key.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const [a,b]=text.split(/\s+/).map(BigInt),mod=20201227n;let x=1n,y=1n;for(let i=0;i<Number(mod);i++){if(x===a){console.log(y.toString());break;}x=x*7n%mod;y=y*b%mod;}
