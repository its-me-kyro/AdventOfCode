// 2020 Day 3 Part 2: Toboggan Trajectory
// Original story: https://adventofcode.com/2020/day/3
// Problem: Multiply tree counts for five slopes.
// Approach: Parameterize traversal and multiply results.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const a=text.split(/\r?\n/);function slope(dx,dy){let n=0;for(let y=dy;y<a.length;y+=dy)n+=a[y][(y/dy*dx)%a[y].length]==='#';return BigInt(n);}const moves=PART===1?[[3,1]]:[[1,1],[3,1],[5,1],[7,1],[1,2]];console.log(moves.reduce((p,[x,y])=>p*slope(x,y),1n).toString());
