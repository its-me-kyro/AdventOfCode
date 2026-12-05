// 2021 Day 13 Part 1: Transparent Origami
// Original story: https://adventofcode.com/2021/day/13
// Problem: Count dots after first fold.
// Approach: Reflect points beyond fold coordinate and deduplicate.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs');
const part=1, glyphs={};
const args=process.argv.slice(2);
if(args.some(x=>x!=='--raster'))throw Error('Unknown option');
let points=new Map();
const folds=[];
for(const line of fs.readFileSync('input.txt','utf8').split(/\r?\n/)){
    const s=line.trim();
    if(!s)continue;
    let m;
    if(m=/^(\d+),(\d+)$/.exec(s)){
        const x=Number(m[1]),y=Number(m[2]);
        if(!Number.isSafeInteger(x)||!Number.isSafeInteger(y))throw Error('Coordinate out of range');
        points.set(x+','+y,[x,y]);
    }else if(m=/^fold along ([xy])=(\d+)$/.exec(s)){
        const k=Number(m[2]);
        if(!Number.isSafeInteger(k))throw Error('Fold out of range');
        folds.push([m[1],k]);
    }else throw Error('Invalid point or fold');
}
for(const [axis,k] of part===1?folds.slice(0,1):folds){
    const next=new Map();
    for(let [x,y] of points.values()){
        if(axis==='x'&&x>k)x=k-(x-k);
        if(axis==='y'&&y>k)y=k-(y-k);
        next.set(x+','+y,[x,y]);
    }
    points=next;
}
if(part===1){console.log(points.size);process.exit(0);}
if(!points.size){console.log('');process.exit(0);}
let x0=Infinity,x1=-Infinity,y0=Infinity,y1=-Infinity;
for(const [x,y] of points.values()){
    x0=Math.min(x,x0);x1=Math.max(x,x1);
    y0=Math.min(y,y0);y1=Math.max(y,y1);
}
const rows=[];
for(let i=0;i<=y1-y0;i++){
    let row='';
    for(let j=0;j<=x1-x0;j++)row+=points.has((x0+j)+','+(y0+i))?'#':'.';
    rows.push(row);
}
let letters='',block=-1;
if(rows.length===6&&!args.includes('--raster')){
    for(let x=0;x<=rows[0].length;x++){
        if(x<rows[0].length&&rows.some(r=>r[x]==='#')){
            if(block===-1)block=x;
        }else if(block!==-1){
            const c=glyphs[rows.map(r=>r.slice(block,x)).join('\n')];
            if(!c){letters='';break;}
            letters+=c;block=-1;
        }
    }
}
console.log(letters||rows.join('\n'));
