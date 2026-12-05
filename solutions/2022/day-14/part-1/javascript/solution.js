// 2022 Day 14 Part 1: Regolith Reservoir
// Original story: https://adventofcode.com/2022/day/14
// Problem: Count sand resting before falling into abyss.
// Approach: Parse rock segments; simulate down/down-left/down-right priority until abyss.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs=require('fs'),part=1;
const occupied=new Set(),key=(x,y)=>x+','+y;
let deep=0;
function add(x,y){occupied.add(key(x,y));deep=Math.max(deep,y);}
for(const row of fs.readFileSync('input.txt','utf8').split(/\r?\n/)){
    const path=[...row.matchAll(/(-?\d+),(-?\d+)/g)].map(m=>[Number(m[1]),Number(m[2])]);
    if(!path.length)continue;
    add(...path[0]);
    for(let i=1;i<path.length;i++){
        let [x,y]=path[i-1];const [u,v]=path[i];
        const dx=Math.sign(u-x),dy=Math.sign(v-y);
        if(dx&&dy)throw Error('diagonal rock');
        while(x!==u||y!==v){x+=dx;y+=dy;add(x,y);}
    }
}
const stack=occupied.has(key(500,0))?[]:[[500,0]],floor=deep+2;
let count=0;
while(stack.length){
    const [x,y]=stack[stack.length-1];
    if(part===1&&y>deep)break;
    let down=false;
    if(part===1||y+1<floor)for(const u of [x,x-1,x+1])if(!occupied.has(key(u,y+1))){
        stack.push([u,y+1]);down=true;break;
    }
    if(!down){occupied.add(key(x,y));stack.pop();count++;}
}
console.log(count);
