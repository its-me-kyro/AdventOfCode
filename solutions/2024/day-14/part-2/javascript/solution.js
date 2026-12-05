// 2024 Day 14 Part 2: Restroom Redoubt
// Original story: https://adventofcode.com/2024/day/14
// Problem: Find time of displayed tree pattern.
// Approach: Search one lcm(width,height) period, score compactness/adjacency and inspect candidate rendering.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const {readFileSync}=require('fs');
const part=2;
const o={width:101n,height:103n,seconds:100n,at:null,raster:false};
const args=process.argv.slice(2);
for(let i=0;i<args.length;i++){
    const k=args[i].slice(2);
    if(args[i]!=='--'+k||!Object.hasOwn(o,k))throw Error('Unknown option');
    if(k==='raster'){o.raster=true;continue;}
    if(!/^\d+$/.test(args[++i]||''))throw Error('Expected nonnegative number');
    o[k]=BigInt(args[i]);
}
const {width:W,height:H}=o,w=Number(W),h=Number(H);
if(w<1||w>999||h<1||h>999||w%2===0||h%2===0)throw Error('Use odd dimensions 1..999');
const mod=(n,d)=>Number((n%d+d)%d);
const robots=readFileSync('input.txt','utf8').trim().split(/\r?\n/).filter(s=>s.trim()).map(ln=>{
    const m=ln.match(/^\s*p=(-?\d+),(-?\d+)\s+v=(-?\d+),(-?\d+)\s*$/);
    if(!m)throw Error('Invalid robot');
    const [x,y,u,v]=m.slice(1).map(BigInt);
    return [mod(x,W),mod(y,H),mod(u,W),mod(v,H)];
});
if(!robots.length||robots.length>1000000)throw Error('Unsupported robot count');
function points(t){
    const a=Number(t%W),b=Number(t%H);
    return robots.map(([x,y,u,v])=>[(x+a*u)%w,(y+b*v)%h]);
}
function raster(t){
    const f=Array.from({length:h},()=>Array(w).fill('.'));
    for(const [x,y] of points(t))f[y][x]='#';
    return f.map(row=>row.join('')).join('\n');
}
function axis(p,limit,k){
    const vals=[];
    for(let t=0;t<p;t++){
        const hist=new Int32Array(limit);
        for(const r of robots)hist[(r[k]+r[k+2]*t)%limit]++;
        let count=0,weighted=0,total=0;
        for(let x=0;x<limit;x++){
            const n=hist[x];total+=n*(x*count-weighted);count+=n;weighted+=n*x;
        }
        vals.push(total);
    }
    return vals;
}
function gcd(a,b){while(b)[a,b]=[b,a%b];return a;}
const lcm=(a,b)=>a/gcd(a,b)*b;
if(part===1){
    const q=[0n,0n,0n,0n],a=Math.floor(w/2),b=Math.floor(h/2);
    for(const [x,y] of points(o.seconds))if(x!==a&&y!==b)q[Number(x>a)+2*Number(y>b)]++;
    console.log(q.reduce((n,k)=>n*k,1n).toString());
}else if(o.at!==null){
    if(!o.raster)throw Error('--at is a raster diagnostic and requires --raster');
    console.log(raster(o.at));
}
else{
    let px=1,py=1;
    for(const r of robots){px=lcm(px,w/gcd(w,r[2]));py=lcm(py,h/gcd(h,r[3]));}
    const x=axis(px,w,0),y=axis(py,h,1);
    let best=Infinity,time=0,tied=0;
    for(let t=0;t<lcm(px,py);t++){
        const score=x[t%px]+y[t%py];
        if(score<best){best=score;time=t;tied=1;}
        else if(score===best)tied++;
    }
    if(tied!==1)throw Error('More than one compact frame; inspect with --at TIME --raster');
    console.log(o.raster?raster(BigInt(time)):time);
}
