// 2024 Day 3 Part 2: Mull It Over
// Original story: https://adventofcode.com/2024/day/3
// Problem: Respect do() and don't() toggles.
// Approach: Scan instruction tokens in order with enabled Boolean state.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
let on=true,ans=0;for(const m of text.matchAll(/mul\(([0-9]{1,3}),([0-9]{1,3})\)|do\(\)|don't\(\)/g)){if(m[0]==='do()')on=true;else if(m[0]==="don't()")on=false;else if(PART===1||on)ans+=Number(m[1])*Number(m[2]);}console.log(ans);
