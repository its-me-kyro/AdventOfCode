// 2017 Day 25 Part 1: The Halting Problem
// Original story: https://adventofcode.com/2017/day/25
// Problem: Compute diagnostic checksum of Turing machine.
// Approach: Parse transition table; simulate sparse tape and count ones after specified steps.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs');
const text=fs.readFileSync('input.txt','utf8');
let state=text.match(/Begin in state (\w+)/)[1];
const steps=Number(text.match(/checksum after (\d+) steps?/)[1]);
if(!Number.isSafeInteger(steps))throw new Error('step count is not a safe integer');
const sections=text.split(/In state (\w+):/).slice(1), transitions=new Map();
for(let i=0;i<sections.length;i+=2){
  const [source,block]=sections.slice(i,i+2);
  const cases=[];
  for(const [,value,write,direction,next] of block.matchAll(/current value is ([01])[^\w]+Write the value ([01])[^\w]+Move one slot to the (left|right)[^\w]+Continue with state (\w+)/g)){
    cases[Number(value)]=[Number(write),direction==='right'?1:-1,next];
  }
  transitions.set(source,cases);
}
let pos=0;
const tape=new Set();
for(let i=0;i<steps;i++){
  const [write,move,next]=transitions.get(state)[Number(tape.has(pos))];
  if(write)tape.add(pos);else tape.delete(pos);
  pos+=move;state=next;
}
console.log(tape.size);
