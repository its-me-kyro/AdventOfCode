// 2019 Day 1 Part 2: The Tyranny of the Rocket Equation
// Original story: https://adventofcode.com/2019/day/1
// Problem: Include fuel's own fuel.
// Approach: Repeat formula until nonpositive and accumulate positive values.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import { readFileSync } from "node:fs";
const lines = readFileSync("input.txt", "utf8").trim().split("\n");
function total(mass: number): number {
  let got = 0;
  while (true) {
    mass = Math.floor(mass / 3) - 2;
    if (mass <= 0) return got;
    got += mass;
  }
}
console.log(lines.reduce((sum, line) => sum + total(Number(line)), 0));
