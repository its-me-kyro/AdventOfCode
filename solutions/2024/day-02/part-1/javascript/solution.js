// 2024 Day 2 Part 1: Red-Nosed Reports
// Original story: https://adventofcode.com/2024/day/2
// Problem: Count reports with monotonic differences of magnitude 1–3.
// Approach: Compute consecutive differences and check all in 1..3 or -3..-1.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
function safe(a){const d=a.slice(1).map((x,i)=>x-a[i]);return d.every(x=>x>=1&&x<=3)||d.every(x=>x<=-1&&x>=-3);}const a=text.split(/\r?\n/).map(l=>l.trim().split(/\s+/).map(Number));console.log(a.filter(r=>safe(r)||PART===2&&r.some((_,i)=>safe(r.filter((_,j)=>i!==j)))).length);
