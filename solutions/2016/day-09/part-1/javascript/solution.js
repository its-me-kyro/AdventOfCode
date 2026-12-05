// 2016 Day 9 Part 1: Explosives in Cyberspace
// Original story: https://adventofcode.com/2016/day/9
// Problem: Find decompressed length without recursion.
// Approach: Parse marker lengths and repetition counts; add A*B and skip consumed bytes.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

"use strict";
const part = 1;
const s = require("node:fs").readFileSync("input.txt","utf8").replace(/\s/g,"");
const marker = /\(([0-9]+)x([0-9]+)\)/y;
const stack = [{end:s.length, factor:1n, total:0n}];
let i=0;
while (true) {
    const current=stack[stack.length-1];
    if (i === current.end) {
        stack.pop();
        if (!stack.length) {console.log(String(current.total));break;}
        stack[stack.length-1].total += current.total * current.factor;
    } else if (s[i] === "(") {
        marker.lastIndex = i;
        const m = marker.exec(s);
        if (!m || marker.lastIndex > current.end) throw Error("Invalid repetition marker");
        i = marker.lastIndex;
        const rawLength = BigInt(m[1]), count = BigInt(m[2]);
        if (rawLength > BigInt(current.end-i)) throw Error("Marker crosses the enclosing range");
        const length = Number(rawLength);
        if (part === 1) {current.total += rawLength * count; i += length;}
        else stack.push({end:i+length, factor:count, total:0n});
    } else {
        const following=s.indexOf("(",i);
        const next=following<0?current.end:Math.min(following,current.end);
        current.total += BigInt(next-i);
        i=next;
    }
}
