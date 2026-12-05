// 2021 Day 3 Part 2: Binary Diagnostic
// Original story: https://adventofcode.com/2021/day/3
// Problem: Find oxygen and CO2 ratings.
// Approach: Filter candidates column by column with prescribed majority/minority tie rules.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const a=text.split(/\r?\n/),n=a[0].length;if(PART===1){let g='';for(let i=0;i<n;i++)g+=a.filter(r=>r[i]==='1').length*2>=a.length?'1':'0';const v=parseInt(g,2);console.log(v*(2**n-1-v));}else{function rating(oxygen){let b=a.slice();for(let i=0;i<n&&b.length>1;i++){const one=b.filter(r=>r[i]==='1').length,zero=b.length-one;const c=!zero||(one&&(oxygen?one>=zero:one<zero))?'1':'0';b=b.filter(r=>r[i]===c);}return parseInt(b[0],2);}console.log(rating(true)*rating(false));}
