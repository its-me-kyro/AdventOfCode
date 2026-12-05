// 2016 Day 3 Part 2: Squares With Three Sides
// Original story: https://adventofcode.com/2016/day/3
// Problem: Interpret triangles vertically in groups of three rows.
// Approach: Transpose each three-row block and apply the triangle test.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
let a=text.split(/\r?\n/).map(l=>l.trim().split(/\s+/).map(Number));if(PART===2){const b=[];for(let i=0;i<a.length;i+=3)for(let j=0;j<3;j++)b.push([a[i][j],a[i+1][j],a[i+2][j]]);a=b;}console.log(a.filter(t=>{t.sort((a,b)=>a-b);return t[0]+t[1]>t[2];}).length);
