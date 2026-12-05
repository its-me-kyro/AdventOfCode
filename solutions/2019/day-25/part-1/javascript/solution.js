// 2019 Day 25 Part 1: Cryostasis
// Original story: https://adventofcode.com/2019/day/25
// Problem: Pass security checkpoint to obtain code.
// Approach: Explore text adventure with VM snapshots, collect safe items, test inventory subsets at checkpoint.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
class VM {
  constructor(program=[]) {
    this.mem = new Map(program.map((v,i)=>[BigInt(i),v]));
    this.ip=0n; this.base=0n; this.dead=false;
  }
  copy(){
    const v=new VM();
    v.mem=new Map(this.mem); v.ip=this.ip; v.base=this.base; v.dead=this.dead;
    return v;
  }
  get(a){
    if(a<0n) throw new Error('negative Intcode address');
    return this.mem.get(a)??0n;
  }
  command(line){
    const input=line===undefined?[]:[...line+'\n'].map(c=>BigInt(c.codePointAt(0)));
    let n=0,out='';
    for(let steps=0;steps<2000000;steps++){
      const instr=this.get(this.ip), op=Number(instr%100n);
      const addr=(j,write=false)=>{
        const mode=Number(instr/10n**BigInt(j+1)%10n), a=this.ip+BigInt(j);
        const x=this.get(a);
        if(mode===0)return x;
        if(mode===1&&!write)return a;
        if(mode===2)return this.base+x;
        throw new Error('invalid Intcode mode');
      };
      const read=j=>this.get(addr(j));
      const save=(j,v)=>{
        const a=addr(j,true);
        if(a<0n)throw new Error('negative Intcode address');
        this.mem.set(a,v);
      };
      if(op===99){this.dead=true;return out;}
      if(op===3){
        if(n===input.length)return out;
        save(1,input[n++]);this.ip+=2n;
      }else if(op===4){out+=String.fromCodePoint(Number(read(1)));this.ip+=2n;}
      else if(op===9){this.base+=read(1);this.ip+=2n;}
      else if(op===5||op===6)this.ip=((read(1)!==0n)===(op===5))?read(2):this.ip+3n;
      else if([1,2,7,8].includes(op)){
        const a=read(1), b=read(2);
        save(3,op===1?a+b:op===2?a*b:BigInt(op===7?a<b:a===b));this.ip+=4n;
      }else throw new Error('unknown Intcode opcode');
    }
    const e=new Error('Intcode command did not return to its prompt');e.timeout=true;throw e;
  }
}
function room(text){
  const matches=[...text.matchAll(/^== (.+) ==$/gm)], m=matches.at(-1);
  if(!m)throw new Error('no room in adventure output: '+text);
  const doors=[],items=[];let dest;
  for(const line of text.slice(m.index+m[0].length).split('\n')){
    if(line==='Doors here lead:')dest=doors;
    else if(line==='Items here:')dest=items;
    else if(line.startsWith('- ')&&dest)dest.push(line.slice(2));
    else if(line)dest=undefined;
  }
  return {name:m[1],doors,items};
}
const code=s=>/typing (\d+) on the keypad/.exec(s)?.[1];
function solve(program){
  const blocked=new Set(['infinite loop','giant electromagnet','escape pod','molten lava','photons']);
  const start=new VM(program), intro=start.command();
  if(code(intro))return code(intro);
  const origin=room(intro).name, checkpoint='Security Checkpoint';
  const graph=new Map(), items=new Map(), found=new Set([origin]), pending=[[start,intro]];
  let pressure;
  for(let i=0;i<pending.length;i++){
    const [vm,text]=pending[i], r=room(text);
    const edges=new Map();graph.set(r.name,edges);
    for(const item of r.items){
      if(blocked.has(item))continue;
      const test=vm.copy();
      try{
        if(!test.command('take '+item).includes(`You take the ${item}.`)||test.dead)continue;
        if(!test.command('drop '+item).includes(`You drop the ${item}.`)||test.dead)continue;
      }catch(e){if(e.timeout)continue;throw e;}
      items.set(item,r.name);
    }
    for(const direction of r.doors){
      const next=vm.copy(), result=next.command(direction);
      if(code(result))return code(result);
      if(result.includes('Alert!')||result.includes('ejected back')){
        if(r.name===checkpoint)pressure=direction;
        continue;
      }
      if(next.dead)continue;
      const dest=room(result).name;
      edges.set(direction,dest);
      if(!found.has(dest)){found.add(dest);pending.push([next,result]);}
    }
  }
  if(pressure===undefined)throw new Error('pressure floor not found');
  const active=start.copy();
  let position=origin;
  function walk(goal){
    const q=[[position,[]]], visited=new Set([position]);
    for(let i=0;i<q.length;i++){
      const [name,path]=q[i];
      if(name===goal){for(const d of path)active.command(d);position=goal;return;}
      for(const [d,dest] of graph.get(name)){
        if(!visited.has(dest)){visited.add(dest);q.push([dest,[...path,d]]);}
      }
    }
    throw new Error('no route to '+goal);
  }
  const inventory=[...items.keys()];
  const operate=(op,item)=>{
    if(!active.command(op+' '+item).includes(`You ${op} the ${item}.`))throw new Error('could not '+op+' '+item);
  };
  for(const [item,site] of items){walk(site);operate('take',item);}
  walk(checkpoint);
  for(const item of inventory)operate('drop',item);
  let prev=0n;
  for(let i=0n;i<(1n<<BigInt(inventory.length));i++){
    const mask=i^(i>>1n), change=mask^prev;
    if(change){
      const index=change.toString(2).length-1;
      operate(mask&change?'take':'drop',inventory[index]);
    }
    const result=active.command(pressure);
    if(code(result))return code(result);
    if(active.dead)throw new Error('adventure ended without a passcode');
    prev=mask;
  }
  throw new Error('no inventory satisfies the pressure floor');
}
console.log(solve(fs.readFileSync('input.txt','utf8').trim().split(',').map(BigInt)));
