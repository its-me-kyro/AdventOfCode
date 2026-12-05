// 2015 Day 1 Part 1: Not Quite Lisp
// Original story: https://adventofcode.com/2015/day/1
// Problem: Compute Santa's final floor from parentheses.
// Approach: Sum +1 for opening and -1 for closing.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import { readFileSync } from "node:fs";
const data = readFileSync("input.txt", "utf8").trim();
const up = [...data].filter((c) => c === "(").length;
console.log(up - (data.length - up));
