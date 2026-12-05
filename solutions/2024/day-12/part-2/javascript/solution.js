// 2024 Day 12 Part 2: Garden Groups
// Original story: https://adventofcode.com/2024/day/12
// Problem: Sum area times number of straight sides.
// Approach: Count convex and concave corners per region cell; total corners equals sides.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const {readFileSync}=require('fs');
const part=2,g=readFileSync('input.txt','utf8').trimEnd().split(/\r?\n/);
const h=g.length,w=g[0].length, dirs=[[1,0],[0,1],[-1,0],[0,-1]];
if(!w||!g.every(row=>row.length===w))throw Error('Invalid map');
const seen=new Uint8Array(w*h);
let total=0n;
for(let y=0;y<h;y++)for(let x=0;x<w;x++){
    if(seen[y*w+x])continue;
    const kind=g[y][x], queue=[y*w+x];
    const same=(a,b)=>a>=0&&a<w&&b>=0&&b<h&&g[b][a]===kind;
    seen[y*w+x]=1;
    let perimeter=0,corners=0;
    for(let n=0;n<queue.length;n++){
        const i=queue[n]%w,j=Math.floor(queue[n]/w);
        for(let k=0;k<4;k++){
            const [dx,dy]=dirs[k],[u,v]=dirs[(k+1)%4],a=i+dx,b=j+dy;
            const first=same(a,b),second=same(i+u,j+v);
            if(!first)perimeter++;
            else if(!seen[b*w+a]){seen[b*w+a]=1;queue.push(b*w+a);}
            if((!first&&!second)||(first&&second&&!same(a+u,b+v)))corners++;
        }
    }
    total+=BigInt(queue.length)*BigInt(part===1?perimeter:corners);
}
console.log(total.toString());
