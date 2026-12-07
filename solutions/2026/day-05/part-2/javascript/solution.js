// 2026 Day 5 Part 2: Rhythmic Factory
// Original story: https://adventofcode.com/2026/day/5
// Problem: Sum every display value reachable from zero with unlimited button presses, provided the display never exceeds four decimal digits.
// Approach: Run breadth-first search over display values 0 through 9999. Ignore transitions that would overflow and enqueue each reachable value only once.
// Provenance: Project contribution; see contribution credit
// Contribution credit: @its-me-kyro
// Version: 26.8

const { readFileSync } = require("node:fs");

const LIMIT = 10000;

function makeButton(label) {
  if (label === "oct") return value => Number(value.toString(8));
  if (label === "bksp") return value => Math.floor(value / 10);

  const kind = label[0];
  if (kind === "*" || kind === "/") {
    // Larger operands behave like LIMIT for reachability on a four-digit screen.
    const operand = Math.min(LIMIT, Number(label.slice(1)));
    return kind === "*"
      ? value => value * operand
      : value => Math.floor(value / operand);
  }
  if (label.includes("->")) {
    const [before, after] = label.split("->");
    return value => Number(String(value).split(before).join(after));
  }
  return value => Number(String(value) + label);
}

function solve(input) {
  const buttons = Array.from(input.matchAll(/\[([^\[\]]+)\]/g), match => makeButton(match[1]));
  const visited = new Uint8Array(LIMIT);
  visited[0] = 1;
  const queue = [0];
  let total = 0;

  for (let head = 0; head < queue.length; head++) {
    const value = queue[head];
    for (const press of buttons) {
      const next = press(value);
      if (next < LIMIT && !visited[next]) {
        visited[next] = 1;
        queue.push(next);
        total += next;
      }
    }
  }
  return total;
}

console.log(solve(readFileSync("input.txt", "utf8")));
