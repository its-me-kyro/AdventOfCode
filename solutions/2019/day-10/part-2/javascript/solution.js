// 2019 Day 10 Part 2: Monitoring Station
// Original story: https://adventofcode.com/2019/day/10
// Problem: Find 200th vaporized asteroid.
// Approach: Group by angle clockwise from up, sort by distance and remove nearest in rotations.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const LASER=true;


const fs=require("node:fs");
const argv=process.argv.slice(2);
let remaining=200;
if(argv.length){
    if(argv.length!==2||argv[0]!=="--nth"||!/^\d+$/.test(argv[1])) throw Error("expected --nth N");
    remaining=Number(argv[1]);
}
if(remaining<1||!Number.isSafeInteger(remaining)) throw Error("--nth must be positive");
const points=[];
fs.readFileSync("input.txt","utf8").split(/\r?\n/).forEach((row,y)=>{
    for(let x=0;x<row.length;++x) if(row[x]==="#") points.push([x,y]);
});
if(!points.length) throw Error("no asteroids");
function gcd(a,b) {a=Math.abs(a);b=Math.abs(b);while(b) [a,b]=[b,a%b];return a;}
function rays([x,y]){
    const result=new Map();
    for(const [a,b] of points){
        const dx=a-x,dy=b-y;
        if(!dx&&!dy) continue;
        const g=gcd(dx,dy), u=dx/g,v=dy/g,k=u+","+v;
        if(!result.has(k)) result.set(k,{u,v,list:[]});
        result.get(k).list.push([g,a,b]);
    }
    return result;
}
let groups;
for(const p of points){
    const candidate=rays(p);
    if(!groups||candidate.size>groups.size) groups=candidate;
}
if(!LASER) console.log(groups.size);
else {
    if(remaining>=points.length) throw Error("fewer asteroids than requested");
    const half=(x,y)=>y>0||(y===0&&x>=0)?0:1;
    const order=[...groups.values()].sort((a,b)=>{
        const x=-a.v,y=a.u,u=-b.v,v=b.u;
        const h=half(x,y)-half(u,v);
        if(h) return h;
        const c=BigInt(x)*BigInt(v)-BigInt(y)*BigInt(u);
        return c>0n?-1:c<0n?1:0;
    });
    for(const r of order) r.list.sort((a,b)=>b[0]-a[0]);
    outer: for(;;) for(const r of order){
        if(!r.list.length) continue;
        const [,x,y]=r.list.pop();
        if(--remaining===0){console.log(x*100+y);break outer;}
    }
}
