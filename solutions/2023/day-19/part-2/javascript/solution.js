// 2023 Day 19 Part 2: Aplenty
// Original story: https://adventofcode.com/2023/day/19
// Problem: Count all accepted x/m/a/s values from 1 to 4000.
// Approach: Recursively split hyperrectangles on thresholds, sum accepted volumes.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text=require('fs').readFileSync('input.txt','utf8');
const workflows=new Map(),items=[];
for(const line of text.split(/\r?\n/)) {
    if(!line.trim())continue;
    if(line.startsWith('{')){
        const item=Object.fromEntries(Array.from(line.matchAll(/([xmas])=(\d+)/g),m=>[m[1],BigInt(m[2])]));
        items.push(Array.from('xmas',k=>item[k]));continue;
    }
    const [name,list]=line.slice(0,-1).split('{');
    workflows.set(name,list.split(',').map(rule=>{
        if(!rule.includes(':'))return [-1,null,0,rule];
        const [cond,to]=rule.split(':');
        return ['xmas'.indexOf(cond[0]),cond[1],Number(cond.slice(2)),to];
    }));
}
function accepted(item){
    const visited=new Set();let state='in';
    while(state!=='A'&&state!=='R'){
        if(visited.has(state))throw new Error('nonterminating item workflow');
        visited.add(state);
        const next=workflows.get(state).find(([i,op,n])=>i<0||(op==='<'?item[i]<BigInt(n):item[i]>BigInt(n)));
        if(!next)throw new Error('missing fallback');
        state=next[3];
    }
    return state==='A';
}
function count(state,box,active){
    if(state==='R')return 0n;
    if(state==='A')return box.reduce((v,[a,b])=>v*BigInt(b-a+1),1n);
    const key=state+'|'+box.flat().join(',');
    if(active.has(key))throw new Error('nonterminating workflow box');
    active.add(key);
    let total=0n,finished=false;
    for(const [i,op,n,to] of workflows.get(state)){
        if(i<0){total+=count(to,box,active);finished=true;break;}
        const [a,b]=box[i];
        const [hit,rest]=op==='<'?[[a,Math.min(b,n-1)],[Math.max(a,n),b]]:
            [[Math.max(a,n+1),b],[a,Math.min(b,n)]];
        if(hit[0]<=hit[1]) {
            const next=box.slice();next[i]=hit;total+=count(to,next,active);
        }
        if(rest[0]>rest[1]){finished=true;break;}
        box=box.slice();box[i]=rest;
    }
    if(!finished)throw new Error('missing fallback');
    active.delete(key);
    return total;
}
if(PART===1) {
    let sum=0n;
    for(const p of items)if(accepted(p))sum+=p.reduce((n,x)=>n+x,0n);
    console.log(sum.toString());
}else{
    const limit=process.argv[2]==='--limit'?Number(process.argv[3]):4000;
    if(!Number.isInteger(limit)||limit<1||limit>55000)throw new Error('limit must be 1..55000');
    console.log(count('in',Array.from({length:4},()=>[1,limit]),new Set()).toString());
}
