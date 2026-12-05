// 2023 Day 2 Part 1: Cube Conundrum
// Original story: https://adventofcode.com/2023/day/2
// Problem: Sum IDs of games possible with given cube limits.
// Approach: Parse draws, compare maximum of each color to limits.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
let ans=0;for(const line of text.split(/\r?\n/)){const [game,draws]=line.split(':'),m={red:0,green:0,blue:0};for(const [,n,c] of draws.matchAll(/(\d+) (red|green|blue)/g))m[c]=Math.max(m[c],Number(n));ans+=PART===1?(m.red<=12&&m.green<=13&&m.blue<=14?Number(game.split(' ')[1]):0):m.red*m.green*m.blue;}console.log(ans);
