// 2026 Day 5 Part 1: Rhythmic Factory
// Original story: https://adventofcode.com/2026/day/5
// Problem: Find the sum of the distinct display values you can reach from zero in at most three button presses.
// Approach: Track newly discovered values one press at a time. Apply every button to each current value and add each display value only once.
// Provenance: Project contribution; see contribution credit
// Contribution credit: @its-me-kyro
// Version: 26.8

'use strict';
const fs = require('node:fs');

function parseButton(label) {
  if (label === 'oct') return value => BigInt(value.toString(8));
  if (label === 'bksp') return value => value / 10n;
  const substitution = /^([0-9]+)->([0-9]+)$/.exec(label);
  if (substitution) {
    const [, from, to] = substitution;
    return value => BigInt(value.toString().split(from).join(to));
  }
  if (/^\*[0-9]+$/.test(label)) {
    const factor = BigInt(label.slice(1));
    return value => value * factor;
  }
  if (/^\/[0-9]+$/.test(label)) {
    const divisor = BigInt(label.slice(1));
    if (divisor > 0n) return value => value / divisor;
  }
  if (/^[0-9]+$/.test(label)) {
    const place = 10n ** BigInt(label.length);
    const suffix = BigInt(label);
    return value => value * place + suffix;
  }
  throw new Error('Unknown button: ' + label);
}

function solve(text) {
  const buttons = Array.from(text.matchAll(/\[([^\[\]]+)\]/g), match => parseButton(match[1]));
  const seen = new Set([0n]);
  let frontier = [0n];
  for (let presses = 0; presses < 3; presses++) {
    const next = [];
    for (const value of frontier) {
      for (const press of buttons) {
        const result = press(value);
        if (!seen.has(result)) {
          seen.add(result);
          next.push(result);
        }
      }
    }
    frontier = next;
  }
  let sum = 0n;
  for (const value of seen) sum += value;
  return sum;
}

console.log(solve(fs.readFileSync('input.txt', 'utf8')).toString());
