// 2021 Day 6 Part 1: Lanternfish
// Original story: https://adventofcode.com/2021/day/6
// Problem: Find population after 80 days.
// Approach: Track counts by timer; shift buckets and add births to timers six and eight.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const fs = require("node:fs");
const argv = process.argv.slice(2);
if (argv.length && (argv.length!==2 || argv[0]!=="--days" || !/^\d+$/.test(argv[1]))) throw Error("Use --days N");
const days = argv.length ? Number(argv[1]) : PART===1 ? 80 : 256;
if (!Number.isSafeInteger(days)) throw Error("Days must be an exact integer");
const text=fs.readFileSync("input.txt","utf8").trim();
let count = Array(9).fill(0n);
for (const s of text ? text.split(",") : []) {
    if (!/^[0-8]$/.test(s.trim())) throw Error("Timer outside 0–8");
    count[Number(s)]++;
}
for (let i=0; i<days; ++i) {
    const births=count[0];
    count=count.slice(1).concat(births);
    count[6]+=births;
}
console.log(count.reduce((a,b)=>a+b,0n).toString());
