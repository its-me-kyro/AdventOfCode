// 2024 Day 2 Part 2: Red-Nosed Reports
// Original story: https://adventofcode.com/2024/day/2
// Problem: Allow removal of one level.
// Approach: Test original and each single deletion for safety.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
function safe(a){const d=a.slice(1).map((x,i)=>x-a[i]);return d.every(x=>x>=1&&x<=3)||d.every(x=>x<=-1&&x>=-3);}const a=text.split(/\r?\n/).map(l=>l.trim().split(/\s+/).map(Number));console.log(a.filter(r=>safe(r)||PART===2&&r.some((_,i)=>safe(r.filter((_,j)=>i!==j)))).length);
