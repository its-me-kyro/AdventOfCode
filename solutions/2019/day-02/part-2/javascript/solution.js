// 2019 Day 2 Part 2: 1202 Program Alarm
// Original story: https://adventofcode.com/2019/day/2
// Problem: Find noun/verb producing target output.
// Approach: Enumerate 0–99 pairs on fresh memory, return 100*noun+verb.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const a=text.split(',').map(Number),args=process.argv.slice(2);function arg(name,d){const i=args.indexOf(name);return i<0?d:Number(args[i+1]);}function run(n,v){const m=a.slice();m[1]=n;m[2]=v;for(let i=0;;i+=4){const op=m[i];if(op===99)return m[0];if(op!==1&&op!==2||[m[i+1],m[i+2],m[i+3]].some(x=>!Number.isInteger(x)||x<0||x>=m.length))throw Error('bad instruction');const x=m[m[i+1]],y=m[m[i+2]];m[m[i+3]]=op===1?x+y:x*y;}}
if(PART===1)console.log(run(arg('--noun',12),arg('--verb',2)));else{const target=arg('--target',19690720);let found=false;outer:for(let n=0;n<100;n++)for(let v=0;v<100;v++){try{if(run(n,v)===target){console.log(100*n+v);found=true;break outer;}}catch{}}if(!found)throw Error('no solution');}
