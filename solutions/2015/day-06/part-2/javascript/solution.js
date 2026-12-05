// 2015 Day 6 Part 2: Probably a Fire Hazard
// Original story: https://adventofcode.com/2015/day/6
// Problem: Sum brightness under increment/decrement/toggle rules.
// Approach: Use integer cells, clamp off to zero, and add two for toggle.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

"use strict";
const fs = require("node:fs");
const part = 2;
const size = 1000;
const grid = part === 1 ? new Uint8Array(size * size) : new Uint32Array(size * size);
for (const raw of fs.readFileSync("input.txt", "utf8").split(/\r?\n/)) {
  const line = raw.trim();
  if (!line) continue;
  const match = /^(turn on|turn off|toggle) (\d+),(\d+) through (\d+),(\d+)$/.exec(line);
  if (!match) throw new Error(`Invalid light command: ${line}`);
  const action = match[1];
  const [x1, y1, x2, y2] = match.slice(2).map(Number);
  const [loX, hiX] = [Math.min(x1, x2), Math.max(x1, x2)];
  const [loY, hiY] = [Math.min(y1, y2), Math.max(y1, y2)];
  if (hiX >= size || hiY >= size) throw new Error("Light coordinate is outside the grid");
  for (let y = loY; y <= hiY; ++y) {
    const start = y * size + loX;
    const end = y * size + hiX + 1;
    if (part === 1 && action !== "toggle") {
      grid.fill(action === "turn on" ? 1 : 0, start, end);
      continue;
    }
    for (let i = start; i < end; ++i) {
      if (part === 1) grid[i] ^= 1;
      else if (action === "turn off") grid[i] = Math.max(0, grid[i] - 1);
      else grid[i] += action === "toggle" ? 2 : 1;
    }
  }
}
console.log(grid.reduce((total, value) => total + value, 0));
