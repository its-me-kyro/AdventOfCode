// 2016 Day 12 Part 1: Leonardo's Monorail
// Original story: https://adventofcode.com/2016/day/12
// Problem: Run assembunny and return register a.
// Approach: Interpret cpy inc dec jnz with register/immediate operands.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs=require('node:fs');
const PART = 1;
const instructions=fs.readFileSync('input.txt','utf8').split(/\r?\n/).map(l=>l.trim()).filter(Boolean).map(l=>l.split(/\s+/));
const registers=new Map([['a',0n],['b',0n],['c',PART===2?1n:0n],['d',0n]]);
const value=x=>registers.has(x)?registers.get(x):BigInt(x);
let pc=0n;
const size=BigInt(instructions.length);
while (0n<=pc && pc<size) {
  const [op,x,y]=instructions[Number(pc)];
  if (op==='cpy') {
    if (!registers.has(y)) throw Error('Unknown destination register ' + y);
    registers.set(y,value(x));
  } else if (op==='inc' || op==='dec') {
    if (!registers.has(x)) throw Error('Unknown register '+x);
    registers.set(x,registers.get(x)+(op==='inc'?1n:-1n));
  } else if (op==='jnz') {
    if (value(x)!==0n) { pc+=value(y); continue; }
  } else throw Error('Unknown instruction '+op);
  pc+=1n;
}
console.log(registers.get('a').toString());
