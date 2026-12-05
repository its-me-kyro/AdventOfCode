// 2020 Day 18 Part 1: Operation Order
// Original story: https://adventofcode.com/2020/day/18
// Problem: Sum expressions evaluated left to right.
// Approach: Recursive descent handles parentheses; fold operators in reading order.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
function evaluate(s){const a=s.match(/\d+|[()+*]/g);let i=0;function atom(){const c=a[i++];if(c==='('){const v=expr(0);if(a[i++]!==')')throw Error('expected )');return v;}return BigInt(c);}function precedence(op){return op==='+'?(PART===2?2:1):op==='*'?1:0;}function expr(min){let v=atom();while(i<a.length&&precedence(a[i])>min){const op=a[i++],r=expr(precedence(op));v=op==='+'?v+r:v*r;}return v;}return expr(0);}console.log(text.split(/\r?\n/).reduce((s,l)=>s+evaluate(l),0n).toString());
