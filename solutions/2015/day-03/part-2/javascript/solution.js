// 2015 Day 3 Part 2: Perfectly Spherical Houses in a Vacuum
// Original story: https://adventofcode.com/2015/day/3
// Problem: Count houses visited by Santa and Robo-Santa alternating moves.
// Approach: Maintain two positions and one shared visited set.
// Provenance: Preserved from uploaded React archive
// Version: 26.5.1

const fs = require("fs");
const moves = fs.readFileSync("input.txt", "utf8").trim();
const dir = { "^": [0, 1], v: [0, -1], ">": [1, 0], "<": [-1, 0] };
const pos = [[0, 0], [0, 0]];
const seen = new Set(["0,0"]);
for (let i = 0; i < moves.length; i++) {
  const [dx, dy] = dir[moves[i]];
  const who = i % 2;
  pos[who][0] += dx;
  pos[who][1] += dy;
  seen.add(pos[who][0] + "," + pos[who][1]);
}
console.log(seen.size);
