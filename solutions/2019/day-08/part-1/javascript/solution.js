// 2019 Day 8 Part 1: Space Image Format
// Original story: https://adventofcode.com/2019/day/8
// Problem: Compute checksum of layer with fewest zeros.
// Approach: Split layers of 25x6, multiply ones and twos in minimum-zero layer.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const DECODE=false, GLYPHS={};
const fs=require("node:fs");
const a=process.argv.slice(2);
let width=25,height=6,raster=false;
for(let i=0;i<a.length;++i) {
    if(a[i]==="--raster") {raster=true;continue;}
    const opt=a[i],n=Number(a[++i]);
    if(!["--width","--height"].includes(opt)||!Number.isSafeInteger(n)||n<1) throw Error("invalid image option");
    if(opt==="--width") width=n; else height=n;
}
const raw=fs.readFileSync("input.txt","utf8").replace(/\s/g,""), size=width*height;
if(!raw.length||raw.length%size||!/^\d+$/.test(raw)) throw Error("invalid image layers");
if(!DECODE) {
    let minimum=Infinity,answer=0;
    for(let i=0;i<raw.length;i+=size){
        const c=Array(10).fill(0);
        for(const v of raw.slice(i,i+size)) c[Number(v)]++;
        if(c[0]<minimum) {minimum=c[0];answer=c[1]*c[2];}
    }
    console.log(answer);
} else {
    if(/[^012]/.test(raw)) throw Error("invalid color");
    const pixels=Array(size).fill("2");
    for(let i=0;i<raw.length;++i) if(pixels[i%size]==="2") pixels[i%size]=raw[i];
    const rows=[];
    for(let i=0;i<size;i+=width) rows.push(pixels.slice(i,i+width).map(c=>c==="1"?"#":".").join(""));
    function decode(){
        if(height!==6||width%5) return "";
        let result="";
        for(let i=0;i<width;i+=5){
            if(rows.some(r=>r[i+4]==="#")) return "";
            const glyph=rows.map(r=>r.slice(i,i+4)).join("\n");
            if(!glyph.includes("#")) continue;
            if(!Object.hasOwn(GLYPHS,glyph)) return "";
            result+=GLYPHS[glyph];
        }
        return result;
    }
    console.log((raster?"":decode())||rows.join("\n"));
}
