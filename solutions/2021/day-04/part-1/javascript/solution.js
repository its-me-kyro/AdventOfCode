// 2021 Day 4 Part 1: Giant Squid
// Original story: https://adventofcode.com/2021/day/4
// Problem: Find score of first winning bingo board.
// Approach: Mark called numbers, detect complete rows/columns, multiply unmarked sum by call.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const fs = require("node:fs");
const [header, ...lines] = fs.readFileSync("input.txt", "utf8").trim().split(/\r?\n/);
const calls = header.split(",").map(Number), values = lines.join(" ").trim().split(/\s+/).map(Number);
if (values.length % 25 !== 0) throw Error("Expected 5-by-5 boards");
const boards = [];
for (let i=0; i<values.length; i+=25) boards.push(values.slice(i,i+25));
const rows = Array.from({length:5}, (_,r) => 31 << (r*5));
const cols = Array.from({length:5}, (_,c) => 1082401 << c);
const winningLines = rows.concat(cols), marks = boards.map(()=>0), won = new Set();
function solve(){
    // Input order breaks a simultaneous win on a custom input.
    for (const call of calls) {
        for (let i=0; i<boards.length; ++i) {
            if (won.has(i)) continue;
            const board = boards[i];
            board.forEach((n,j) => { if (n===call) marks[i] |= 1<<j; });
            if (winningLines.some(m => (marks[i] & m)===m)) {
                won.add(i);
                if (PART===1 || won.size===boards.length)
                    return call * board.reduce((a,n,j)=>a+((marks[i]&(1<<j)) ? 0 : n),0);
            }
        }
    }
    throw Error("No requested winning board after all draws");
}
console.log(solve());
