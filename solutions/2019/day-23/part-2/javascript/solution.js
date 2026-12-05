// 2019 Day 23 Part 2: Category Six
// Original story: https://adventofcode.com/2019/day/23
// Problem: Find repeated NAT y value.
// Approach: Track true network idleness, inject last NAT packet into node zero, compare consecutive injected y values.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
'use strict';
const fs=require('node:fs');
let count=50;
if(process.argv.length!==2){
 if(process.argv.length!==4||process.argv[2]!=='--nodes'||!/^\d+$/.test(process.argv[3]))throw Error('expected --nodes N');
 count=Number(process.argv[3]);if(count<1||count>254)throw Error('expected 1–254 nodes');
}
class NIC{
 constructor(program,address){
  this.mem=new Map(program.map((v,i)=>[BigInt(i),v]));
  this.pc=0n;this.base=0n;this.queue=[BigInt(address)];this.partial=[];this.halted=false;
 }
 get(i){if(i<0n)throw Error('negative address');return this.mem.get(i)??0n;}
 run(){
  let activity=false,gaveIdle=false;
  while(!this.halted){
   const op=this.get(this.pc);if(op<0n)throw Error('negative instruction');
   const opcode=Number(op%100n);
   const ref=(i,write=false)=>{
    const mode=op/(10n**(i+1n))%10n;
    let v=this.get(this.pc+i);
    if(mode===2n)v+=this.base;
    else if(mode===1n&&!write)v=this.pc+i;
    else if(mode!==0n)throw Error('invalid parameter mode');
    if(v<0n)throw Error('negative address');
    return v;
   };
   const load=i=>this.get(ref(i));
   switch(opcode){
   case 1:case 2:case 7:case 8:{
    const a=load(1n),b=load(2n);
    this.mem.set(ref(3n,true),opcode===1?a+b:opcode===2?a*b:opcode===7?BigInt(a<b):BigInt(a===b));
    this.pc+=4n;break;
   }
   case 3:{
    let val;
    if(this.queue.length){val=this.queue.shift();activity=true;}
    else if(gaveIdle)return [null,activity,true];
    else{val=-1n;gaveIdle=true;}
    this.mem.set(ref(1n,true),val);this.pc+=2n;break;
   }
   case 4:
    this.partial.push(load(1n));activity=true;this.pc+=2n;
    if(this.partial.length===3){const p=this.partial;this.partial=[];return [p,activity,false];}
    break;
   case 5:case 6:this.pc=(load(1n)!==0n)===(opcode===5)?load(2n):this.pc+3n;break;
   case 9:this.base+=load(1n);this.pc+=2n;break;
   case 99:this.halted=true;break;
   default:throw Error('unknown opcode '+opcode);
   }
  }
  return [null,activity,this.partial.length===0];
 }
}
const program=fs.readFileSync('input.txt','utf8').trim().split(',').map(s=>BigInt(s.trim()));
const nodes=Array.from({length:count},(_,i)=>new NIC(program,i));
let latest=null,lastY=null;
outer: for(;;){
 let activity=false,allWaiting=true;
 for(const vm of nodes){
  const [packet,moved,waiting]=vm.run();
  activity ||= moved; allWaiting &&= waiting;
  if(!packet)continue;
  const [addr,x,y]=packet;
  if(addr===255n){
   if(PART===1){console.log(y.toString());break outer;}
   latest=[x,y];
  }else if(addr>=0n&&addr<BigInt(count)&&!nodes[Number(addr)].halted)nodes[Number(addr)].queue.push(x,y);
  else throw Error('invalid destination');
 }
 if(nodes.every(vm=>vm.halted))throw Error('all nodes halted without answer');
 if(PART===2&&latest&&allWaiting&&!activity&&nodes.every(vm=>!vm.queue.length&&!vm.partial.length)){
  if(latest[1]===lastY){console.log(lastY.toString());break;}
  if(nodes[0].halted)throw Error('NAT cannot deliver to halted node');
  nodes[0].queue.push(...latest);lastY=latest[1];
 }
}
