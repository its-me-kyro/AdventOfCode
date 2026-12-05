// 2018 Day 14 Part 2: Chocolate Charts
// Original story: https://adventofcode.com/2018/day/14
// Problem: Find first occurrence of input digit pattern.
// Approach: Check suffix after each appended digit or use streaming KMP.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs'), PART=2;
const text=fs.readFileSync('input.txt','utf8').trim();
if(!/^\d+$/.test(text)) throw Error('expected a decimal recipe input');
let recipes=new Uint8Array(1024), length=0, a=0,b=1,q=0;
const pat=Array.from(text,Number), prefix=new Int32Array(pat.length), n=Number(text);
for(let i=1,j=0;i<pat.length;++i){
  while(j&&pat[i]!==pat[j]) j=prefix[j-1];
  if(pat[i]===pat[j]) ++j;
  prefix[i]=j;
}
function append(d){
  if(length===recipes.length){const r=new Uint8Array(length*2);r.set(recipes);recipes=r;}
  recipes[length++]=d;
  if(PART===2){
    while(q&&d!==pat[q]) q=prefix[q-1];
    if(d===pat[q]) ++q;
    if(q===pat.length){console.log(length-q);process.exit(0);}
  }
}
append(3);append(7);
while(PART===2||length<n+10){
  const sum=recipes[a]+recipes[b];
  if(sum>=10) append(1);
  append(sum%10);
  a=(a+1+recipes[a])%length;b=(b+1+recipes[b])%length;
}
console.log(Array.from(recipes.slice(n,n+10)).join(''));
