// 2015 Day 5 Part 1: Doesn't He Have Intern-Elves For This?
// Original story: https://adventofcode.com/2015/day/5
// Problem: Count strings meeting vowel, double-letter and forbidden-pair rules.
// Approach: Count vowels, scan adjacent pairs, reject ab cd pq xy.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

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
