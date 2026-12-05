// 2015 Day 9 Part 1: All in a Single Night
// Original story: https://adventofcode.com/2015/day/9
// Problem: Find shortest route visiting every location exactly once.
// Approach: Enumerate permutations or use subset DP keyed by visited set and last city.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

"use strict";
const fs = require("node:fs");
const part = 1;
const distances = new Map();
function add(left, right, distance) {
  if (!distances.has(left)) distances.set(left, new Map());
  distances.get(left).set(right, distance);
}
for (const line of fs.readFileSync("input.txt", "utf8").split(/\r?\n/)) {
  if (!line.trim()) continue;
  const match = /^(\S+) to (\S+) = (\d+)$/.exec(line.trim());
  if (!match) throw new Error(`Invalid route: ${line}`);
  const [, left, right, distance] = match;
  add(left, right, BigInt(distance));
  add(right, left, BigInt(distance));
}

const cities = [...distances.keys()];
const bits = new Map(cities.map((city, i) => [city, 1n << BigInt(i)]));
const better = (a, b) => part === 1 ? a < b : a > b;
// The city is the outer key; each inner map tracks visited subsets.
let states = new Map(cities.map(city => [city, new Map([[bits.get(city), 0n]])]));
for (let depth = 1; depth < cities.length; ++depth) {
  const next = new Map(cities.map(city => [city, new Map()]));
  for (const [city, byMask] of states) {
    for (const [seen, length] of byMask) {
      for (const [other, edge] of distances.get(city)) {
        const bit = bits.get(other);
        if ((bit & seen) !== 0n) continue;
        const arriving = next.get(other);
        const mask = seen | bit, candidate = length + edge;
        if (!arriving.has(mask) || better(candidate, arriving.get(mask))) arriving.set(mask, candidate);
      }
    }
  }
  states = next;
}
let answer;
for (const byMask of states.values())
  for (const value of byMask.values())
    if (answer === undefined || better(value, answer)) answer = value;
if (answer === undefined) throw new Error("No route visits every city exactly once");
console.log(answer.toString());
