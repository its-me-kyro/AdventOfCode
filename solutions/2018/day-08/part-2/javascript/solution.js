// 2018 Day 8 Part 2: Memory Maneuver
// Original story: https://adventofcode.com/2018/day/8
// Problem: Compute root value.
// Approach: Leaves sum metadata; parents use metadata as one-based child references.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const PART = 2;
const text = fs.readFileSync('input.txt', 'utf8');
const words = text.trim().split(/\s+/);
let at = 0;
function read() {
  if (at >= words.length || !/^\d+$/.test(words[at])) throw new Error('Malformed tree');
  return BigInt(words[at++]);
}
function frame() { return { remaining: read(), metadata: read(), children: [] }; }
const stack = [frame()];
let total=0n, root=0n;
while (stack.length) {
  const node=stack[stack.length-1];
  if (node.remaining>0n) { --node.remaining; stack.push(frame()); continue; }
  let value=0n;
  for (let i=0n; i<node.metadata; ++i) {
    const entry=read(); total+=entry;
    if (!node.children.length) value+=entry;
    else if (entry>0n && entry<=BigInt(node.children.length)) value+=node.children[Number(entry-1n)];
  }
  stack.pop();
  if (stack.length) stack[stack.length-1].children.push(value);
  else root=value;
}
if (at!==words.length) throw new Error('Extra tree data');
console.log((PART===1?total:root).toString());
