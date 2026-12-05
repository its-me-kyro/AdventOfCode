// 2021 Day 9 Part 2: Smoke Basin
// Original story: https://adventofcode.com/2021/day/9
// Problem: Multiply three largest basin sizes.
// Approach: Flood-fill connected non-nine cells under puzzle basin assumptions.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const fs=require("node:fs");
const g=fs.readFileSync("input.txt","utf8").trim().split(/\r?\n/).map(s=>s.trim()), h=g.length,w=g[0].length;
if (!g.every(row=>row.length===w && /^[0-9]+$/.test(row))) throw Error("Expected rectangular digit grid");
function neighbors(i){
    const y=Math.floor(i/w), x=i%w, out=[];
    if (y) out.push(i-w); if (y+1<h) out.push(i+w);
    if (x) out.push(i-1); if (x+1<w) out.push(i+1);
    return out;
}
const grid=g.join(""), low=Array.from(grid, (c,i)=>neighbors(i).every(j=>c<grid[j]));
if (PART===1) {
    console.log(low.reduce((n,v,i)=>n+(v?1+Number(grid[i]):0),0));
} else {
    const seen=new Uint8Array(grid.length), sizes=[];
    // Puzzle-domain non-nine components each contain one strict low.
    for (let i=0;i<grid.length;i++) {
        if (grid[i]==="9"||seen[i]) continue;
        const stack=[i];seen[i]=1; let size=0,minima=0;
        while (stack.length) {
            const p=stack.pop();size++;minima+=Number(low[p]);
            for (const q of neighbors(p)) if (!seen[q]&&grid[q]!=="9") {seen[q]=1;stack.push(q);}
        }
        if (minima!==1) throw Error("Non-nine region does not contain one strict low point");
        sizes.push(size);
    }
    if (sizes.length<3) throw Error("Need at least three basins");
    sizes.sort((a,b)=>b-a);
    console.log(sizes.slice(0,3).reduce((a,b)=>a*BigInt(b),1n).toString());
}
