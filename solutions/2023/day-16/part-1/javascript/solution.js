// 2023 Day 16 Part 1: The Floor Will Be Lava
// Original story: https://adventofcode.com/2023/day/16
// Problem: Count energized cells from starting beam.
// Approach: Traverse states (cell,direction), split/reflect per tile, stop repeats.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const g=require('fs').readFileSync('input.txt','utf8').trimEnd().split(/\r?\n/);
const H=g.length,W=g[0].length,D=[[0,1],[1,0],[0,-1],[-1,0]];
if(!W || !g.every(row=>row.length===W)) throw new Error('nonrectangular grid');
function energize(y,x,d) {
    const stack=[[y,x,d]], seen=new Uint8Array(H*W);
    let count=0;
    while(stack.length) {
        const [r,c,k]=stack.pop();
        if(r<0||r>=H||c<0||c>=W)continue;
        const idx=r*W+c, bit=1<<k;
        if(seen[idx]&bit)continue;
        if(!seen[idx])++count;
        seen[idx]|=bit;
        const t=g[r][c];
        let ds;
        if(t==='/') ds=[3-k];
        else if(t==='\\') ds=[k^1];
        else if(t==='|'&&k%2===0) ds=[1,3];
        else if(t==='-'&&k%2===1) ds=[0,2];
        else if('.|-'.includes(t)) ds=[k];
        else throw new Error('unknown tile');
        for(const n of ds) stack.push([r+D[n][0],c+D[n][1],n]);
    }
    return count;
}
let best=energize(0,0,0);
if(PART===2) {
    for(let y=0;y<H;y++)best=Math.max(best,energize(y,0,0),energize(y,W-1,2));
    for(let x=0;x<W;x++)best=Math.max(best,energize(0,x,1),energize(H-1,x,3));
}
console.log(best);
