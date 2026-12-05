// 2019 Day 8 Part 2: Space Image Format
// Original story: https://adventofcode.com/2019/day/8
// Problem: Decode image.
// Approach: For each pixel take first nontransparent layer value, then render.
// Provenance: third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source
// Version: 26.5.1

'use strict';
// Glyph data only: Benjamin Soyka, advent-of-code-ocr
// https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a
// MIT License
//
// Copyright (c) 2020, 2025 Benjamin Soyka
//
// Permission is hereby granted, free of charge, to any person obtaining a copy of
// this software and associated documentation files (the "Software"), to deal in
// the Software without restriction, including without limitation the rights to
// use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
// the Software, and to permit persons to whom the Software is furnished to do so,
// subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
// FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
// COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
// IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
// CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
const DECODE=true, GLYPHS={".##.\n#..#\n#..#\n####\n#..#\n#..#": "A", "###.\n#..#\n###.\n#..#\n#..#\n###.": "B", ".##.\n#..#\n#...\n#...\n#..#\n.##.": "C", "####\n#...\n###.\n#...\n#...\n####": "E", "####\n#...\n###.\n#...\n#...\n#...": "F", ".##.\n#..#\n#...\n#.##\n#..#\n.###": "G", "#..#\n#..#\n####\n#..#\n#..#\n#..#": "H", ".###\n..#.\n..#.\n..#.\n..#.\n.###": "I", "..##\n...#\n...#\n...#\n#..#\n.##.": "J", "#..#\n#.#.\n##..\n#.#.\n#.#.\n#..#": "K", "#...\n#...\n#...\n#...\n#...\n####": "L", ".##.\n#..#\n#..#\n#..#\n#..#\n.##.": "O", "###.\n#..#\n#..#\n###.\n#...\n#...": "P", "###.\n#..#\n#..#\n###.\n#.#.\n#..#": "R", ".###\n#...\n#...\n.##.\n...#\n###.": "S", "#..#\n#..#\n#..#\n#..#\n#..#\n.##.": "U", "#...\n#...\n.#.#\n..#.\n..#.\n..#.": "Y", "####\n...#\n..#.\n.#..\n#...\n####": "Z"};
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
