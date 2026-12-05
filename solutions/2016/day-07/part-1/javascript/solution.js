// 2016 Day 7 Part 1: Internet Protocol Version 7
// Original story: https://adventofcode.com/2016/day/7
// Problem: Count addresses with TLS support.
// Approach: Split bracketed and unbracketed segments; require ABBA outside and none inside.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

"use strict";
const part = 1;
const lines = require("node:fs").readFileSync("input.txt","utf8").split(/\r?\n/).filter(Boolean);
function abba(s) {
    for(let i=3;i<s.length;i++) if(s[i]===s[i-3] && s[i-1]===s[i-2] && s[i]!==s[i-1]) return true;
    return false;
}
function abas(s, inverse) {
    const found = [];
    for(let i=2;i<s.length;i++) if(s[i]===s[i-2] && s[i]!==s[i-1])
        found.push(inverse ? s[i-1]+s[i] : s[i]+s[i-1]);
    return found;
}
function supports(line) {
    const segments=line.split(/[\[\]]/);
    const outside=segments.filter((_,i)=> i%2===0), inside=segments.filter((_,i)=> i%2===1);
    if(part===1) return outside.some(abba) && !inside.some(abba);
    const insidePairs=new Set(inside.flatMap(s=>abas(s,true)));
    return outside.some(s=>abas(s,false).some(pair=>insidePairs.has(pair)));
}
console.log(lines.filter(supports).length);
