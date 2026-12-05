// 2016 Day 8 Part 2: Two-Factor Authentication
// Original story: https://adventofcode.com/2016/day/8
// Problem: Read displayed letters.
// Approach: Render final pixel grid and decode the glyphs.
// Provenance: third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source
// Version: 26.5.1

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
const GLYPHS = {".##.\n#..#\n#..#\n####\n#..#\n#..#": "A", "###.\n#..#\n###.\n#..#\n#..#\n###.": "B", ".##.\n#..#\n#...\n#...\n#..#\n.##.": "C", "####\n#...\n###.\n#...\n#...\n####": "E", "####\n#...\n###.\n#...\n#...\n#...": "F", ".##.\n#..#\n#...\n#.##\n#..#\n.###": "G", "#..#\n#..#\n####\n#..#\n#..#\n#..#": "H", ".###\n..#.\n..#.\n..#.\n..#.\n.###": "I", "..##\n...#\n...#\n...#\n#..#\n.##.": "J", "#..#\n#.#.\n##..\n#.#.\n#.#.\n#..#": "K", "#...\n#...\n#...\n#...\n#...\n####": "L", ".##.\n#..#\n#..#\n#..#\n#..#\n.##.": "O", "###.\n#..#\n#..#\n###.\n#...\n#...": "P", "###.\n#..#\n#..#\n###.\n#.#.\n#..#": "R", ".###\n#...\n#...\n.##.\n...#\n###.": "S", "#..#\n#..#\n#..#\n#..#\n#..#\n.##.": "U", "#...\n#...\n.#.#\n..#.\n..#.\n..#.": "Y", "####\n...#\n..#.\n.#..\n#...\n####": "Z"};

"use strict";
const fs=require("node:fs");
const part=2;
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
