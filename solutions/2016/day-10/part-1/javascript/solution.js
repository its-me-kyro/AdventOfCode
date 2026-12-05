// 2016 Day 10 Part 1: Balance Bots
// Original story: https://adventofcode.com/2016/day/10
// Problem: Identify bot comparing chips 17 and 61.
// Approach: Queue bots with two chips; distribute lower/higher to configured destinations.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const PART = 1;
const args = process.argv.slice(2);
if (args.length && (args.length !== 3 || args[0] !== '--chips' || !args.slice(1).every(x => /^\d+$/.test(x)))) {
  throw Error('Use --chips low high to choose sample values');
}
const target = (args.length ? args.slice(1).map(Number) : [17, 61]).sort((a,b) => a-b);
const bots = new Map(), outputs = new Map(), routes = new Map();
function list(map, key) {
  if (!map.has(key)) map.set(key, []);
  return map.get(key);
}
for (const line of fs.readFileSync('input.txt','utf8').split(/\r?\n/)) {
  if (!line.trim()) continue;
  let m = /^value (\d+) goes to bot (\d+)$/.exec(line);
  if (m) {
    list(bots, Number(m[2])).push(Number(m[1]));
    continue;
  }
  m = /^bot (\d+) gives low to (bot|output) (\d+) and high to (bot|output) (\d+)$/.exec(line);
  if (!m) throw Error('Unrecognized instruction: ' + line);
  routes.set(Number(m[1]), [[m[2],Number(m[3])],[m[4],Number(m[5])]]);
}
const ready = [...bots.keys()].filter(id => bots.get(id).length >= 2);
function solve() {
  for (let head = 0; head < ready.length; head++) {
    const id = ready[head], chips = bots.get(id);
    if (chips.length !== 2 || !routes.has(id)) throw Error('Invalid ready bot');
    const sorted = chips.slice().sort((a,b) => a-b);
    if (PART === 1 && sorted.every((v,i) => v === target[i])) return id;
    chips.length = 0;
    routes.get(id).forEach(([kind,dest], i) => {
      const bin = list(kind === 'bot' ? bots : outputs, dest);
      bin.push(sorted[i]);
      if (kind === 'bot' && bin.length === 2) ready.push(dest);
    });
  }
  if (PART === 1) throw Error('No bot compared the requested chips');
  if (![0,1,2].every(i => outputs.get(i)?.length === 1)) throw Error('Outputs 0, 1 and 2 need exactly one chip');
  return [0,1,2].reduce((product,i) => product * BigInt(outputs.get(i)[0]), 1n);
}
console.log(solve().toString());
