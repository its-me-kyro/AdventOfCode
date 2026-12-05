// 2022 Day 1 Part 1: Calorie Counting
// Original story: https://adventofcode.com/2022/day/1
// Problem: Find highest elf calorie total.
// Approach: Split groups at blank lines and sum each.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import { readFileSync } from "node:fs";
const elves = readFileSync("input.txt", "utf8").trim().split("\n\n")
  .map((block) => block.split("\n").reduce((s, n) => s + Number(n), 0));
console.log(Math.max(...elves));
