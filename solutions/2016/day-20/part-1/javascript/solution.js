// 2016 Day 20 Part 1: Firewall Rules
// Original story: https://adventofcode.com/2016/day/20
// Problem: Find lowest IP not covered by blocked intervals.
// Approach: Sort and merge overlapping/adjacent ranges, then find first gap.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("node:fs");
const args = process.argv.slice(2), maxAddress = 4294967295;
const limit = args.length === 2 && args[0] === "--max" ? Number(args[1]) : maxAddress;
if ((args.length && (args.length !== 2 || args[0] !== "--max" || !/^\d+$/.test(args[1]))) ||
    !Number.isSafeInteger(limit) || limit < 0 || limit > maxAddress) throw Error("Invalid address limit");
const ranges = [];
for (const line of fs.readFileSync("input.txt", "utf8").split(/\r?\n/)) {
    if (!line.trim()) continue;
    const m = /^\s*(\d+)\s*-\s*(\d+)\s*$/.exec(line);
    if (!m) throw Error("Invalid interval");
    const lo = Number(m[1]), hi = Number(m[2]);
    if (lo > hi || hi > maxAddress) throw Error("Reversed or out-of-domain interval");
    if (lo <= limit) ranges.push([lo, Math.min(hi, limit)]);
}
ranges.sort((a, b) => a[0] - b[0]);
let cursor = 0, missing = 0;
for (const [lo, hi] of ranges) {
    if (cursor < lo) {
        if (1 === 1) {
            console.log(cursor);
            process.exit(0);
        }
        missing += lo - cursor;
    }
    cursor = Math.max(cursor, hi + 1);
}
if (1 === 1) {
    if (cursor > limit) throw Error("No allowed address");
    console.log(cursor);
} else console.log(missing + limit + 1 - cursor);
