// 2016 Day 8 Part 1: Two-Factor Authentication
// Original story: https://adventofcode.com/2016/day/8
// Problem: Find number of lit screen pixels.
// Approach: Maintain Boolean matrix and implement rect plus modular row/column rotations.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

"use strict";
const fs=require("node:fs");
const part=1;
let w=50,h=6,raster=false;
for (let i=2;i<process.argv.length;i++) {
    const key=process.argv[i];
    if(key==="--width") w=Number(process.argv[++i]);
    else if(key==="--height") h=Number(process.argv[++i]);
    else if(key==="--raster") raster=true;
    else throw Error("Unknown option "+key);
}
if(!Number.isInteger(w)||!Number.isInteger(h)||w<=0||h<=0) throw Error("Screen dimensions must be positive integers");
const screen=Array.from({length:h},()=>Array(w).fill(false));
for(const raw of fs.readFileSync("input.txt","utf8").split(/\r?\n/)) {
    const line=raw.trim();
    if(!line) continue;
    let m;
    if((m=/^rect (\d+)x(\d+)$/.exec(line))) {
        const x=+m[1], y=+m[2];
        if(x>w||y>h) throw Error("Rectangle out of range");
        for(let row=0;row<y;row++) screen[row].fill(true,0,x);
    } else if((m=/^rotate row y=(\d+) by (\d+)$/.exec(line))) {
        const y=+m[1],n=Number(BigInt(m[2])%BigInt(w));
        if(y>=h) throw Error("Row out of range");
        if(n) screen[y]=screen[y].slice(-n).concat(screen[y].slice(0,-n));
    } else if((m=/^rotate column x=(\d+) by (\d+)$/.exec(line))) {
        const x=+m[1],n=Number(BigInt(m[2])%BigInt(h));
        if(x>=w) throw Error("Column out of range");
        const col=screen.map(row=>row[x]);
        for(let y=0;y<h;y++) screen[(y+n)%h][x]=col[y];
    } else throw Error("Invalid display command "+line);
}
if(part===1) console.log(screen.flat().filter(Boolean).length);
else {
    const rows=screen.map(row=>row.map(v=>v?"#":".").join(""));
    function decode() {
        if(h!==6||w%5) return null;
        let result="";
        for(let i=0;i<w;i+=5) {
            if(rows.some(row=>row[i+4]==="#")) return null;
            const glyph=rows.map(row=>row.slice(i,i+4)).join("\n");
            if(!glyph.includes("#")) continue;
            if(!GLYPHS[glyph]) return null;
            result+=GLYPHS[glyph];
        }
        return result || null;
    }
    console.log((raster?null:decode()) || rows.join("\n"));
}
