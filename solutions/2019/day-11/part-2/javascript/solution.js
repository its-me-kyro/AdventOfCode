// 2019 Day 11 Part 2: Space Police
// Original story: https://adventofcode.com/2019/day/11
// Problem: Render registration from starting white panel.
// Approach: Run with origin white and display final white cells.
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

'use strict';
const part=2, source=require('fs').readFileSync('input.txt','utf8').trim().split(',').map(BigInt);
class Machine{
 constructor(memory,ip=0n,base=0n){this.m=memory;this.ip=ip;this.base=base;}
 fork(){return new Machine(new Map(this.m),this.ip,this.base);}
 get(a){if(a<0n)throw Error('Negative memory address');return this.m.get(a)??0n;}
 run(q){
  for(;;){
   const ins=this.get(this.ip), op=Number(ins%100n);
   const addr=(k,write=false)=>{const z=BigInt(k),m=ins/(10n**(z+1n))%10n,raw=this.get(this.ip+z);let a;if(m===0n)a=raw;else if(m===2n)a=raw+this.base;else if(m===1n&&!write)a=this.ip+z;else throw Error('Invalid parameter mode');if(a<0n)throw Error('Negative memory address');return a;};
   const read=k=>this.get(addr(k));
   if(op===99)return ['halt',null];
   if([1,2,7,8].includes(op)){
    const a=read(1),b=read(2);this.m.set(addr(3,true),op===1?a+b:op===2?a*b:op===7?BigInt(a<b):BigInt(a===b));this.ip+=4n;
   }else if(op===3){if(!q.length)return ['input',null];this.m.set(addr(1,true),q.shift());this.ip+=2n;
   }else if(op===4){const a=read(1);this.ip+=2n;return ['out',a];
   }else if(op===5||op===6){this.ip=(read(1)!==0n)===(op===5)?read(2):this.ip+3n;
   }else if(op===9){this.base+=read(1);this.ip+=2n;}
   else throw Error('Invalid opcode '+op);
  }
 }
}
const vm=new Machine(new Map(source.map((x,i)=>[BigInt(i),x])));
const key=(x,y)=>x+','+y;
const glyphs={".##.\n#..#\n#..#\n####\n#..#\n#..#": "A", "###.\n#..#\n###.\n#..#\n#..#\n###.": "B", ".##.\n#..#\n#...\n#...\n#..#\n.##.": "C", "####\n#...\n###.\n#...\n#...\n####": "E", "####\n#...\n###.\n#...\n#...\n#...": "F", ".##.\n#..#\n#...\n#.##\n#..#\n.###": "G", "#..#\n#..#\n####\n#..#\n#..#\n#..#": "H", "###\n.#.\n.#.\n.#.\n.#.\n###": "I", "..##\n...#\n...#\n...#\n#..#\n.##.": "J", "#..#\n#.#.\n##..\n#.#.\n#.#.\n#..#": "K", "#...\n#...\n#...\n#...\n#...\n####": "L", ".##.\n#..#\n#..#\n#..#\n#..#\n.##.": "O", "###.\n#..#\n#..#\n###.\n#...\n#...": "P", "###.\n#..#\n#..#\n###.\n#.#.\n#..#": "R", ".###\n#...\n#...\n.##.\n...#\n###.": "S", "#..#\n#..#\n#..#\n#..#\n#..#\n.##.": "U", "#...\n#...\n.#.#\n..#.\n..#.\n..#.": "Y", "####\n...#\n..#.\n.#..\n#...\n####": "Z"};

const board=new Map(),painted=new Set(),q=[],dirs=[[0,-1],[1,0],[0,1],[-1,0]];
if(part===2)board.set('0,0',1);
let x=0,y=0,face=0,pending=null;
for(;;){
 const [e,v]=vm.run(q);
 if(e==='halt')break;
 if(e==='input'){q.push(BigInt(board.get(key(x,y))||0));continue;}
 if(v!==0n&&v!==1n)throw Error('Invalid paint/turn code');
 if(pending===null)pending=Number(v);
 else{board.set(key(x,y),pending);painted.add(key(x,y));pending=null;face=(face+(v?1:3))%4;const [dx,dy]=dirs[face];x+=dx;y+=dy;}
}
if(pending!==null)throw Error('Incomplete paint/turn pair');
if(part===1)console.log(painted.size);
else{
 const white=Array.from(board).filter(e=>e[1]).map(e=>e[0].split(',').map(Number));
 if(!white.length){console.log('');process.exit(0);}
 const xs=white.map(p=>p[0]),ys=white.map(p=>p[1]),rows=[];
 const l=Math.min(...xs),r=Math.max(...xs);
 for(let j=Math.min(...ys);j<=Math.max(...ys);j++){let row='';for(let i=l;i<=r;i++)row+=board.get(key(i,j))?'#':'.';rows.push(row);}
 function decode(){
  if(rows.length!==6||process.argv.includes('--raster'))return null;
  const fill=i=>rows.some(r=>r[i]==='#');let ans='';
  for(let i=0;i<rows[0].length;){if(!fill(i)){i++;continue;}let j=i+1;while(j<rows[0].length&&fill(j))j++;const c=glyphs[rows.map(r=>r.slice(i,j)).join('\n')];if(!c)return null;ans+=c;i=j;}
  return ans;
 }
 console.log(decode()||rows.join('\n'));
}
