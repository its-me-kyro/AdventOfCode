// 2020 Day 22 Part 1: Crab Combat
// Original story: https://adventofcode.com/2020/day/22
// Problem: Score winning deck.
// Approach: Simulate queues, winner appends own card then loser's.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const [a,b]=text.split(/\r?\n\s*\r?\n/).map(t=>t.split(/\r?\n/).slice(1).map(Number));function play(a,b){const seen=new Set();while(a.length&&b.length){const key=a.join(',')+'|'+b.join(',');if(PART===2&&seen.has(key))return [1,a];seen.add(key);const x=a.shift(),y=b.shift();const w=PART===2&&a.length>=x&&b.length>=y?play(a.slice(0,x),b.slice(0,y))[0]:x>y?1:2;if(w===1)a.push(x,y);else b.push(y,x);}return a.length?[1,a]:[2,b];}const deck=play(a,b)[1];console.log(deck.reduce((s,x,i)=>s+x*(deck.length-i),0));
