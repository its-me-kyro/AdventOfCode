// 2015 Day 13 Part 1: Knights of the Dinner Table
// Original story: https://adventofcode.com/2015/day/13
// Problem: Maximize circular seating happiness.
// Approach: Combine directed edge weights and enumerate permutations fixing one guest.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('node:fs');
const edges = new Map();
const people = new Set();
for (const line of fs.readFileSync('input.txt', 'utf8').trim().split(/\r?\n/)) {
  if (!line.trim()) continue;
  const words = line.replace(/\.$/, '').split(/\s+/);
  const a = words[0], b = words.at(-1);
  people.add(a); people.add(b);
  if (!edges.has(a)) edges.set(a, new Map());
  edges.get(a).set(b, Number(words[3]) * (words[2] === 'gain' ? 1 : -1));
}
if (false) people.add(null);
const guests = [...people];
function weight(a, b) {
  return (edges.get(a)?.get(b) ?? 0) + (edges.get(b)?.get(a) ?? 0);
}
let best = -Infinity;
function visit(i, score) {
  if (i === guests.length) {
    best = Math.max(best, score + weight(guests.at(-1), guests[0]));
    return;
  }
  for (let j = i; j < guests.length; j++) {
    [guests[i], guests[j]] = [guests[j], guests[i]];
    visit(i + 1, score + weight(guests[i - 1], guests[i]));
    [guests[i], guests[j]] = [guests[j], guests[i]];
  }
}
if (guests.length) visit(1, 0);
console.log(guests.length ? best : 0);
