// 2015 Day 7 Part 1: Some Assembly Required
// Original story: https://adventofcode.com/2015/day/7
// Problem: Evaluate wire a in a circuit of bitwise gates.
// Approach: Parse dependency expressions and memoize recursive 16-bit evaluation.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

"use strict";
const fs = require("node:fs");
const part = 1;
const mask = 0xffff;
const circuit = new Map();
for (const line of fs.readFileSync("input.txt", "utf8").split(/\r?\n/)) {
  if (!line.trim()) continue;
  const [expression, wire] = line.split("->").map(s => s.trim());
  circuit.set(wire, expression.split(/\s+/));
}

function evaluateA(override = undefined) {
  const memo = new Map();
  const visiting = new Set();
  function signal(token) {
    if (/^\d+$/.test(token)) return Number(BigInt(token) & 0xffffn);
    if (token === "b" && override !== undefined) return override;
    if (memo.has(token)) return memo.get(token);
    if (visiting.has(token)) throw new Error("Circuit dependency cycle");
    if (!circuit.has(token)) throw new Error(`Undefined wire: ${token}`);
    visiting.add(token);
    const fields = circuit.get(token);
    let value;
    if (fields.length === 1) value = signal(fields[0]);
    else if (fields.length === 2 && fields[0] === "NOT") value = ~signal(fields[1]);
    else {
      const [left, operator, right] = fields;
      const a = signal(left), b = signal(right);
      switch (operator) {
        case "AND": value = a & b; break;
        case "OR": value = a | b; break;
        case "LSHIFT": value = b >= 16 ? 0 : a << b; break;
        case "RSHIFT": value = b >= 16 ? 0 : a >>> b; break;
        default: throw new Error(`Unknown gate: ${operator}`);
      }
    }
    value &= mask;
    visiting.delete(token);
    memo.set(token, value);
    return value;
  }
  return signal("a");
}

const initial = evaluateA();
console.log(part === 1 ? initial : evaluateA(initial));
