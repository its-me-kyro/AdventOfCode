// 2016 Day 18 Part 2: Like a Rogue
// Original story: https://adventofcode.com/2016/day/18
// Problem: Count safe tiles across 400000 rows.
// Approach: Use integer bitsets and XOR shifted rows or rolling arrays.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("node:fs");
const args = process.argv.slice(2);
const rows = args.length === 2 && args[0] === "--rows" ? Number(args[1]) : 400000;
const line = fs.readFileSync("input.txt", "utf8").trim();
if ((args.length && (args.length !== 2 || args[0] !== "--rows")) ||
    !Number.isSafeInteger(rows) || rows < 1 || !/^[.^]+$/.test(line) ||
    !Number.isSafeInteger(rows * line.length)) throw Error("Invalid tile row or row count");
let prev = new Uint8Array(line.length + 2), next = new Uint8Array(prev.length);
for (let i = 0; i < line.length; i++) prev[i + 1] = Number(line[i] === "^");
let safe = 0;
for (let y = 0; y < rows; y++) {
    for (let i = 1; i <= line.length; i++) {
        safe += 1 - prev[i];
        // Leave the imaginary edge tiles safe in both buffers.
        next[i] = prev[i - 1] ^ prev[i + 1];
    }
    [prev, next] = [next, prev];
}
console.log(safe);
