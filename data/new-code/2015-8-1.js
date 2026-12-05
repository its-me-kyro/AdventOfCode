"use strict";
const fs = require("node:fs");
const part = 1;
function difference(line) {
  if (part === 2) return 2 + [...line].filter(c => c === '"' || c === "\\").length;
  let decoded = 0;
  for (let i = 1; i < line.length - 1; ++decoded) {
    if (line[i] !== "\\") ++i;
    else i += line[i + 1] === "x" ? 4 : 2;
  }
  return line.length - decoded;
}
const lines = fs.readFileSync("input.txt", "utf8").split(/\r?\n/).map(s => s.trim()).filter(Boolean);
console.log(lines.reduce((sum, line) => sum + difference(line), 0));
