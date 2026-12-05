// 2017 Day 8 Part 1: I Heard You Like Registers
// Original story: https://adventofcode.com/2017/day/8
// Problem: Find largest final register after conditional updates.
// Approach: Parse instructions, default registers to zero, execute predicates and inc/dec.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const compare = { '<': (a,b) => a < b, '>': (a,b) => a > b, '<=': (a,b) => a <= b,
  '>=': (a,b) => a >= b, '==': (a,b) => a === b, '!=': (a,b) => a !== b };
const registers = new Map();
const get = k => {
  if (!registers.has(k)) registers.set(k, 0n);
  return registers.get(k);
};
let peak = 0n;
for (const line of require('fs').readFileSync('input.txt', 'utf8').split(/\r?\n/)) {
  if (!line.trim()) continue;
  const [target, action, amount, , check, predicate, value] = line.trim().split(/\s+/);
  const before = get(target);
  if (compare[predicate](get(check), BigInt(value))) {
    const after = before + (action === 'inc' ? 1n : -1n) * BigInt(amount);
    registers.set(target, after);
    if (after > peak) peak = after;
  }
}
let final = null;
for (const val of registers.values()) if (final === null || val > final) final = val;
console.log((PART === 1 ? final ?? 0n : peak).toString());
