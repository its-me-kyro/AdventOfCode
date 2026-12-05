'use strict';
const fs = require('node:fs');
const PART = 2;
const text = fs.readFileSync('input.txt', 'utf8');
const polymer = text.trim();
function remaining(omit = 0) {
  const stack = [];
  for (let i = 0; i < polymer.length; ++i) {
    const unit = polymer.charCodeAt(i);
    if ((unit | 32) === omit) continue;
    if (stack.length && (stack[stack.length - 1] ^ unit) === 32) stack.pop();
    else stack.push(unit);
  }
  return stack.length;
}
let answer = remaining();
if (PART === 2) {
  for (let letter = 97; letter <= 122; ++letter) answer = Math.min(answer, remaining(letter));
}
console.log(answer);
