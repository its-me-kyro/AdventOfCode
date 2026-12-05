// 2018 Day 21 Part 2: Chronal Conversion
// Original story: https://adventofcode.com/2018/day/21
// Problem: Find initial r0 giving longest run before halt.
// Approach: Collect comparison values until repeat; return last unique, optimizing verified loops.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text=require('node:fs').readFileSync('input.txt','utf8');
const lines=text.trim().split(/\r?\n/).map(l=>l.trim().split(/\s+/));const ip=+lines.shift()[1];
const p=lines.map(([o,a,b,c])=>[o,+a,+b,+c]), ra=new Set('addr addi mulr muli banr bani borr bori setr gtri gtrr eqri eqrr'.split(' ')),
 rb=new Set('addr mulr banr borr gtir gtrr eqir eqrr'.split(' '));
const probes=p.map(([o,a,b],i)=>o==='eqrr'&&((a===0)!==(b===0))?i:-1).filter(i=>i>=0);
if(probes.length!==1||ip===0)throw Error('expected one register-zero halt comparison');
const probe=probes[0], [,pa,pb,flag]=p[probe], watch=pa||pb;
const same=(a,b)=>!!a&&a.every((v,i)=>v===b[i]);
if(probe+3!==p.length||(!same(p[probe+1],['addr',flag,ip,ip])&&!same(p[probe+1],['addr',ip,flag,ip])))throw Error('halt branch does not exit on equality');
for(let i=0;i<p.length;i++){const[o,a,b,c]=p[i];
 if(c===0||(i!==probe&&((ra.has(o)&&a===0)||(rb.has(o)&&b===0))))throw Error('register zero is used outside halt comparison');
}
const fast=new Map();
for(let i=0;i+9<p.length;i++){
 const s=p.slice(i,i+10),q=s[0][3],t=s[1][3],k=s[2][2],d=s[3][2];
 if(new Set([q,t,d,ip]).size!==4||k<=0||s[0][0]!=='seti'||s[0][1]!==0)continue;
 if(!same(s[1],['addi',q,1,t])||!same(s[2],['muli',t,k,t])||!same(s[3],['gtrr',t,d,t])||(!same(s[4],['addr',t,ip,ip])&&!same(s[4],['addr',ip,t,ip])))continue;
 if(!same(s[5],['addi',ip,1,ip])||s[6][0]!=='seti'||s[6][1]!==i+8||s[6][3]!==ip||!same(s[7],['addi',q,1,q]))continue;
 if(s[8][0]!=='seti'||s[8][1]!==i||s[8][3]!==ip||s[9][0]!=='setr'||s[9][1]!==q||s[9][3]!==d)continue;
 fast.set(i,[q,t,BigInt(k),d]);
}
function solve(){
 const r=Array(6).fill(0n),states=new Set(),values=new Set();let last;
 for(let pc=0;pc>=0&&pc<p.length;pc=Number(r[ip]+1n)){
  r[ip]=BigInt(pc);const [o,a,b,c]=p[pc];
  if(pc===probe){
   const val=r[watch];if(PART===1)return val;
   const state=r.join(',');if(states.has(state))return last;
   states.add(state);if(!values.has(val)){values.add(val);last=val;}r[c]=0n;
  } else if(fast.has(pc)&&r[fast.get(pc)[3]]>=0n){const [q,t,k,d]=fast.get(pc);r[q]=r[d]/k;r[t]=1n;r[d]=r[q];r[ip]=BigInt(pc+9);}
  else {
   const x=ra.has(o)?r[a]:BigInt(a),y=rb.has(o)?r[b]:BigInt(b);
   const prefix=o.slice(0,3);
   if(prefix==='add')r[c]=x+y;else if(prefix==='mul')r[c]=x*y;else if(prefix==='ban')r[c]=x&y;
   else if(prefix==='bor')r[c]=x|y;else if(prefix==='set')r[c]=x;else if(o.startsWith('gt'))r[c]=x>y?1n:0n;
   else if(o.startsWith('eq'))r[c]=x===y?1n:0n;else throw Error('bad operation');
  }
 }
 if(PART===2&&last!==undefined)return last;
 throw Error('no reachable comparison');
}
console.log(solve().toString());
