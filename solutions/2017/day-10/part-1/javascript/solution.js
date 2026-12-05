// 2017 Day 10 Part 1: Knot Hash
// Original story: https://adventofcode.com/2017/day/10
// Problem: Multiply first two elements after one circular reversal round.
// Approach: Reverse spans modulo 256 while updating position and skip.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("node:fs");

function sparseHash(lengths, size, rounds) {
  const ring = Array.from({length:size}, (_,i)=>i);
  let position=0, skip=0;
  for(let round=0;round<rounds;round++) for(const length of lengths) {
    if(!Number.isInteger(length) || length<0 || length>size) throw Error("invalid knot length");
    for(let i=0;i<Math.floor(length/2);i++) {
      const a=(position+i)%size,b=(position+length-1-i)%size;
      [ring[a],ring[b]]=[ring[b],ring[a]];
    }
    position=(position+length+skip)%size;
    skip++;
  }
  return ring;
}
function denseHash(payload) {
  const ring=sparseHash([...payload,17,31,73,47,23],256,64);
  return Array.from({length:16},(_,i)=>ring.slice(16*i,16*i+16).reduce((a,b)=>a^b,0));
}

const part=1;
const raw=fs.readFileSync("input.txt");
let end=raw.length;
while(end && (raw[end-1]===10 || raw[end-1]===13)) end--;
const data=raw.subarray(0,end);
if(part===1) {
  const args=process.argv.slice(2);
  const size=args.length===2 && args[0]==="--size"?Number(args[1]):256;
  if(!Number.isInteger(size) || size<2 || (args.length && !(args.length===2 && args[0]==="--size"))) throw Error("usage: solution.js [--size N]");
  const input=data.toString();
  const lengths=input.trim()?input.split(",").map(x=>Number(x)):[];
  const result=sparseHash(lengths,size,1);
  console.log(result[0]*result[1]);
} else console.log(Buffer.from(denseHash(data)).toString("hex"));
