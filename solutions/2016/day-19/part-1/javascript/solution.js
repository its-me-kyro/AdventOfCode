// 2016 Day 19 Part 1: An Elephant Named Joseph
// Original story: https://adventofcode.com/2016/day/19
// Problem: Find survivor when removing next elf in circle.
// Approach: Use Josephus formula 2(n-largest power of 2)+1.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("node:fs");
const n = BigInt(fs.readFileSync("input.txt", "utf8").trim());
if (n < 1n) throw Error("The circle must contain at least one elf");
let power = 1n, winner;
if (1 === 1) {
    while (2n * power <= n) power *= 2n;
    winner = 2n * (n - power) + 1n;
} else {
    while (3n * power <= n) power *= 3n;
    winner = n === power ? n : n - power <= power ? n - power : power + 2n * (n - 2n * power);
}
console.log(winner.toString());
