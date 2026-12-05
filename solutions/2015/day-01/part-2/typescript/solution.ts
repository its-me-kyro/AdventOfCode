// 2015 Day 1 Part 2: Not Quite Lisp
// Original story: https://adventofcode.com/2015/day/1
// Problem: Find the first basement entry.
// Approach: Scan prefix sums; return the first 1-based index with value -1.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import { readFileSync } from "node:fs";
const data = readFileSync("input.txt", "utf8").trim();
let floor = 0;
for (let i = 0; i < data.length; i++) {
  floor += data[i] === "(" ? 1 : -1;
  if (floor === -1) {
    console.log(i + 1);
    break;
  }
}
