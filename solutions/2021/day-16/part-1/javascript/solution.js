// 2021 Day 16 Part 1: Packet Decoder
// Original story: https://adventofcode.com/2021/day/16
// Problem: Sum version numbers in binary packet tree.
// Approach: Convert hex to bits, recursively parse literal/operator packets by declared length or count.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('fs');
const PART = 1;
const raw = fs.readFileSync('input.txt','utf8').trim();
if(!/^[0-9a-f]+$/i.test(raw)) throw Error('Invalid hex');
const bits=Array.from(raw,c=>parseInt(c,16).toString(2).padStart(4,'0')).join('');
let p=0;
function get(n){if(p+n>bits.length)throw Error('Truncated packet');const z=parseInt(bits.slice(p,p+n),2);p+=n;return z;}
function packet(){
  let versions=get(3);const op=get(3), vals=[];
  if(op===4){
    let x=0n;
    for(;;){const more=get(1);x=16n*x+BigInt(get(4));if(!more)return [versions,x];}
  }
  function child(){const [v,x]=packet();versions+=v;vals.push(x);}
  if(get(1)){const count=get(11);for(let i=0;i<count;i++)child();}
  else{
    const size=get(15),end=p+size;
    if(end>bits.length)throw Error('Truncated operator');
    while(p<end)child();
    if(p!==end)throw Error('Subpacket exceeds operator length');
  }
  if(!vals.length)throw Error('Empty operator');
  if(op>=5){
    if(vals.length!==2)throw Error('Invalid comparison arity');
    const [a,b]=vals;
    return [versions,BigInt(op===5?a>b:op===6?a<b:a===b)];
  }
  let x;
  if(op===0)x=vals.reduce((a,b)=>a+b,0n);
  else if(op===1)x=vals.reduce((a,b)=>a*b,1n);
  else if(op===2)x=vals.reduce((a,b)=>a<b?a:b);
  else x=vals.reduce((a,b)=>a>b?a:b);
  return [versions,x];
}
const [v,x]=packet();
if(bits.slice(p).includes('1'))throw Error('Nonzero bits after outer packet');
console.log(String(PART===1?v:x));
