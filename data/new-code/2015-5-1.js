"use strict";
const fs = require("node:fs");
const part = 1;

function isNice(text) {
  if (part === 1) {
    return [...text].filter(c => "aeiou".includes(c)).length >= 3
      && /([a-z])\1/.test(text) && !/ab|cd|pq|xy/.test(text);
  }
  const first = new Map();
  let repeated = false;
  let separated = false;
  for (let i = 0; i + 1 < text.length; ++i) {
    const pair = text.slice(i, i + 2);
    if (!first.has(pair)) first.set(pair, i);
    if (i - first.get(pair) >= 2) repeated = true;
    if (text[i] === text[i + 2]) separated = true;
  }
  return repeated && separated;
}

console.log(fs.readFileSync("input.txt", "utf8").split(/\r?\n/).filter(isNice).length);
