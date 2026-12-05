// 2022 Day 7 Part 2: No Space Left On Device
// Original story: https://adventofcode.com/2022/day/7
// Problem: Find smallest directory freeing enough space.
// Approach: Compute required deletion from capacity and current usage, minimize qualifying size.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART=2;
const fs=require('node:fs');
const root='[]',dirs=new Map([[root,0n]]),files=new Map();
let here=[];
function child(name){
  if(!name||name==='.'||name==='..'||name.includes('/')) throw Error('Invalid path name');
  return [...here,name];
}
for(const raw of fs.readFileSync('input.txt','utf8').split(/\r?\n/)){
  const line=raw.trim();
  if(!line||line==='$ ls') continue;
  if(line.startsWith('$ cd ')){
    const name=line.slice(5);
    here=name==='/'?[]:name==='..'?here.slice(0,-1):child(name);
    const key=JSON.stringify(here);
    if(files.has(key)) throw Error('File used as directory');
    dirs.set(key,0n);
  }else if(line.startsWith('dir ')){
    const key=JSON.stringify(child(line.slice(4)));
    if(files.has(key)) throw Error('Conflicting listing');
    dirs.set(key,0n);
  }else{
    const m=line.match(/^(\d+) (.+)$/);
    if(!m) throw Error('Invalid directory listing');
    const path=child(m[2]),key=JSON.stringify(path),size=BigInt(m[1]);
    if(dirs.has(key)||(files.has(key)&&files.get(key).size!==size)) throw Error('Conflicting listing');
    files.set(key,{path,size});
  }
}
for(const {path,size} of files.values()) for(let n=0;n<path.length;++n){
  const key=JSON.stringify(path.slice(0,n));dirs.set(key,dirs.get(key)+size);
}
const sizes=[...dirs.values()],need=dirs.get(root)-40000000n;
let answer=0n;
if(PART===1) for(const n of sizes){if(n<=100000n) answer+=n;}
else if(need>0n){
  answer=dirs.get(root);
  for(const n of sizes) if(n>=need && n<answer) answer=n;
}
console.log(answer.toString());
