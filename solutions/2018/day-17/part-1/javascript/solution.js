// 2018 Day 17 Part 1: Reservoir Research
// Original story: https://adventofcode.com/2018/day/17
// Problem: Count water reached within clay y-range.
// Approach: Flow downward until blocked, spread sideways; fill rows only if bounded, recurse on spills.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;

const fs=require('fs');
const clay=new Set(), flow=new Set(), settled=new Set();
const key=(x,y)=>x+','+y;
let lo=Infinity,hi=-Infinity;
for(const line of fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/)){
    const m=line.match(/^([xy])=(\d+), [xy]=(\d+)\.\.(\d+)$/);
    if(!m)throw Error('Invalid clay line');
    const [,axis,f,a,b]=m;
    for(let i=+a;i<=+b;i++){
        const x=axis==='x'?+f:i,y=axis==='x'?i:+f;
        clay.add(key(x,y));lo=Math.min(lo,y);hi=Math.max(hi,y);
    }
}
const frame=(x,y)=>({x,y,s:0,l:x,r:x,wall:false});
const stack=[frame(500,0)];
let support=false;
while(stack.length){
    const f=stack.at(-1),{x,y,s,l,r,wall}=f;
    if(s===0){
        const k=key(x,y);
        if(clay.has(k)||settled.has(k)){stack.pop();support=true;}
        else if(y>hi||flow.has(k)){stack.pop();support=false;}
        else{flow.add(k);f.s=1;stack.push(frame(x,y+1));}
    }else if(s===1){
        if(!support)stack.pop();else f.s=2;
    }else if(s===2){
        if(clay.has(key(l-1,y))){f.wall=true;f.s=4;}
        else{--f.l;f.s=3;flow.add(key(f.l,y));stack.push(frame(f.l,y+1));}
    }else if(s===3) f.s=support?2:4;
    else if(s===4){
        if(clay.has(key(r+1,y))){
            if(wall)for(let u=l;u<=r;u++)settled.add(key(u,y));
            stack.pop();support=wall;
        }else{++f.r;f.s=5;flow.add(key(f.r,y));stack.push(frame(f.r,y+1));}
    }else if(support)f.s=4;else stack.pop();
}
let total=0;
for(const p of PART===1?flow:settled){const y=+p.split(',')[1];total+=lo<=y&&y<=hi;}
console.log(total);
