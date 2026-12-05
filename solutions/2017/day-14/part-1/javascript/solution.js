// 2017 Day 14 Part 1: Disk Defragmentation
// Original story: https://adventofcode.com/2017/day/14
// Problem: Count used squares in 128 knot-hash rows.
// Approach: Hash key-row, convert to 128 bits and sum popcounts.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require("node:fs");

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

const input=fs.readFileSync("input.txt");
let end=input.length;
while(end && (input[end-1]===10 || input[end-1]===13))end--;
const key=input.subarray(0,end);
const n=128,grid=new Uint8Array(n*n);
let used=0;
for(let y=0;y<n;y++){
  const row=denseHash(Buffer.concat([key,Buffer.from("-"+y)]));
  for(let x=0;x<n;x++){
    const bit=(row[x>>3]>>(7-(x&7)))&1;
    grid[y*n+x]=bit;used+=bit;
  }
}
if(1===1)console.log(used);
else {
  let regions=0;
  for(let p=0;p<grid.length;p++)if(grid[p]){
    regions++;grid[p]=0;
    const todo=[p];
    const push=q=>{if(grid[q]){grid[q]=0;todo.push(q);}};
    while(todo.length){
      const q=todo.pop(),x=q%n,y=Math.floor(q/n);
      if(x>0)push(q-1);
      if(x+1<n)push(q+1);
      if(y>0)push(q-n);
      if(y+1<n)push(q+n);
    }
  }
  console.log(regions);
}
