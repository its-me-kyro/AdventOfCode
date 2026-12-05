// 2019 Day 1 Part 1: The Tyranny of the Rocket Equation
// Original story: https://adventofcode.com/2019/day/1
// Problem: Sum fuel per module mass.
// Approach: Compute floor(m/3)-2 for each mass.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

import { readFileSync } from "node:fs";
const lines = readFileSync("input.txt", "utf8").trim().split("\n");
const fuel = (m: number) => Math.floor(m / 3) - 2;
console.log(lines.reduce((sum, line) => sum + fuel(Number(line)), 0));
