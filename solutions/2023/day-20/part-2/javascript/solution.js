// 2023 Day 20 Part 2: Pulse Propagation
// Original story: https://adventofcode.com/2023/day/20
// Problem: Find first low pulse to rx.
// Approach: Detect full network cycles or analyze independent feeder periods/phases and combine congruences, verify topology.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('fs');
const PART=2;
const modules=new Map(), incoming=new Map(), flip=new Map(), mem=new Map();
function parents(n){return incoming.get(n)||[];}
for(const line of fs.readFileSync('input.txt','utf8').split(/\r?\n/)){
 if(!line.trim())continue;
 const [raw,right]=line.split(' -> '),kind=/^[%&]/.test(raw)?raw[0]:'b',name=kind==='b'?raw:raw.slice(1),dest=right.split(', ');
 modules.set(name,[kind,dest]);
 for(const d of dest){if(!incoming.has(d))incoming.set(d,[]);if(!incoming.get(d).includes(name))incoming.get(d).push(name);}
}
for(const [n,[k]] of modules){if(k==='%')flip.set(n,false);if(k==='&')mem.set(n,new Map(parents(n).map(p=>[p,false])));}
function press(track=null){
 const q=[['button','broadcaster',false,[]]],counts=[0,0],events=new Map();let low=false;
 for(let head=0;head<q.length;head++){
  if(head>=1000000)throw Error('press did not quiesce within the event guard');
  let [src,dst,value,path]=q[head];
  counts[+value]++;if(dst==='rx'&&!value)low=true;
  if(dst===track){if(!events.has(src))events.set(src,[]);events.get(src).push([path,value]);}
  if(!modules.has(dst))continue;
  const [kind,dests]=modules.get(dst);
  if(kind==='%'){if(value)continue;value=!flip.get(dst);flip.set(dst,value);}
  else if(kind==='&'){mem.get(dst).set(src,value);value=![...mem.get(dst).values()].every(Boolean);}
  dests.forEach((d,i)=>q.push([dst,d,value,track===null?[]:[...path,i]]));
 }
 return [counts,low,events];
}
const state=names=>names.map(n=>flip.has(n)?+flip.get(n):[...(mem.get(n)||new Map()).values()].map(Number).join('')).join('/');
function decomposition(){
 if(parents('rx').length!==1||parents('broadcaster').length)return null;
 const gate=parents('rx')[0];
 if(!mem.has(gate)||!parents(gate).length)return null;
 const used=new Set(),branches=new Map();
 for(const source of parents(gate)){
  const cone=new Set(),todo=[source];
  while(todo.length){
   const n=todo.pop();
   if(n===gate)return null;
   if(n==='broadcaster'||cone.has(n))continue;
   cone.add(n);todo.push(...parents(n));
  }
  for(const n of cone){if(used.has(n))return null;used.add(n);}
  branches.set(source,[...cone].sort());
 }
 return [gate,branches];
}
function gcd(a,b){while(b)[a,b]=[b,a%b];return a;}
function mod(x,m){return (x%m+m)%m;}
function inv(x,m){let old=x,r=m,s=1n,t=0n;while(r){let q=old/r;[old,r]=[r,old%r];[s,t]=[t,s-q*t];}return mod(s,m);}
function crt(a,m,b,n){
 const g=gcd(m,n);if((b-a)%g)return null;
 const q=n/g,k=q===1n?0n:mod((b-a)/g*inv(m/g,q),q);
 return [a+m*k,m*q];
}
function compare(a,b){
 if(a.length!==b.length)return a.length-b.length;
 for(let i=0;i<a.length;i++)if(a[i]!==b[i])return a[i]-b[i];
 return 0;
}
function firstLow(){
 const plan=decomposition();
 if(!plan){
  const seen=new Set(),names=[...modules.keys()].sort();
  for(let i=1;;i++){
   const key=state(names);if(seen.has(key))return -1;
   seen.add(key);if(press()[1])return i;
  }
 }
 const [gate,branches]=plan;
 const seen=new Map(),hist=new Map(),cyc=new Map();
 for(const s of branches.keys()){seen.set(s,new Map());hist.set(s,[]);}
 let i=0;
 for(;;i++){
  for(const [s,ns] of branches)if(!cyc.has(s)){
   const key=state(ns)+';'+Number(mem.get(gate).get(s)),a=seen.get(s);
   if(a.has(key))cyc.set(s,[a.get(key),i-a.get(key)]);else a.set(key,i);
  }
  if(cyc.size===branches.size)break;
  const starts=new Map(mem.get(gate)),[,low,events]=press(gate);
  if(low)return i+1;
  for(const s of branches.keys())hist.get(s).push([starts.get(s),events.get(s)||[]]);
 }
 const lower=BigInt(i+1),allowed=new Map();let best=null;
 for(const [t,[start,period]] of cyc)for(let j=start;j<start+period;j++){
  for(const [rank,value] of hist.get(t)[j][1]){
   if(!value)continue;
   const rules=[];let valid=true;
   for(const [s,[base,n]] of cyc)if(s!==t){
    const key=JSON.stringify([s,rank]);
    if(!allowed.has(key)){
     const hits=[];
     for(let u=base;u<base+n;u++){
      let [high,events]=hist.get(s)[u];
      for(const [trail,pulse] of events){if(compare(trail,rank)>=0)break;high=pulse;}
      if(high)hits.push(BigInt((u+1)%n));
     }
     allowed.set(key,hits);
    }
    const rs=allowed.get(key);
    if(!rs.length){valid=false;break;}
    if(rs.length<n)rules.push([BigInt(n),rs]);
   }
   if(!valid)continue;
   let states=[[BigInt((j+1)%period),BigInt(period)]];
   rules.sort((a,b)=>a[1].length-b[1].length);
   for(const [n,rs] of rules){
    const next=new Map();
    for(const [a,m] of states)for(const b of rs){const k=crt(a,m,b,n);if(k)next.set(k.join(','),k);}
    states=[...next.values()];if(!states.length)break;
   }
   for(const [a,m] of states){
    const candidate=a<lower?a+((lower-a+m-1n)/m)*m:a;
    if(best===null||candidate<best)best=candidate;
   }
  }
 }
 return best===null?-1:best;
}
if(PART===1){
 const args=process.argv.slice(2);
 if(args.length&&(args.length!==2||args[0]!=='--presses'||!/^\d+$/.test(args[1])))throw Error('use --presses N');
 const n=args.length?Number(args[1]):1000;
 if(!Number.isSafeInteger(n))throw Error("unsupported press count");
 let a=0n,b=0n;
 for(let i=0;i<n;i++){const [[x,y]]=press();a+=BigInt(x);b+=BigInt(y);}
 console.log(String(a*b));
}else console.log(String(firstLow()));
