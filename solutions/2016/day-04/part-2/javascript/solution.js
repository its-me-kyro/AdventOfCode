// 2016 Day 4 Part 2: Security Through Obscurity
// Original story: https://adventofcode.com/2016/day/4
// Problem: Find North Pole storage sector.
// Approach: Caesar-shift letters by sector ID modulo 26 and search decrypted names.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

"use strict";
const fs = require("node:fs");
const part = 2;
let total = 0n;
const matches = [];
for (const line of fs.readFileSync("input.txt","utf8").split(/\r?\n/)) {
    if (!line.trim()) continue;
    const room = /^([a-z-]+)-(\d+)\[([a-z]{5})\]$/.exec(line.trim());
    if (!room) throw Error(`Invalid room entry: ${line}`);
    const [, name, sectorText, checksum] = room;
    const counts = new Map();
    for (const c of name) if (c !== "-") counts.set(c, (counts.get(c) || 0) + 1);
    const expected = [...counts.keys()].sort((a,b) => counts.get(b)-counts.get(a) || a.localeCompare(b,"en")).slice(0,5).join("");
    if (expected !== checksum) continue;
    const sector = BigInt(sectorText);
    total += sector;
    if (part === 2) {
        const shift = Number(sector % 26n);
        const revealed = [...name].map(c => c === "-" ? " " : String.fromCharCode(97 + (c.charCodeAt(0)-97+shift)%26)).join("");
        if (revealed === "northpole object storage") matches.push(sector);
    }
}
if (part === 2 && matches.length !== 1) throw Error("Expected exactly one real northpole object storage room");
console.log(String(part === 1 ? total : matches[0]));
