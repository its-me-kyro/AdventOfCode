// 2018 Day 18 Part 2: Settlers of The North Pole
// Original story: https://adventofcode.com/2018/day/18
// Problem: Find value after one billion minutes.
// Approach: Detect repeated entire grid, jump by cycle length.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;

const fs=require('fs');
let state=fs.readFileSync('input.txt','utf8').trimEnd().split(/\r?\n/);
const h=state.length,w=state[0].length;
if(!w||state.some(row=>row.length!==w))throw Error('Nonrectangular acre grid');
const seen=new Map(), max=PART===1?10:1_000_000_000;
let t=0;
while(t<max){
    const key=state.join('\n');
    if(seen.has(key)){
        const period=t-seen.get(key), skip=Math.floor((max-t)/period);
        if(skip){t+=skip*period;continue;}
    }
    seen.set(key,t);
    state=state.map((row,y)=>[...row].map((c,x)=>{
        let trees=0,yards=0;
        for(let b=Math.max(0,y-1);b<Math.min(h,y+2);b++)
            for(let a=Math.max(0,x-1);a<Math.min(w,x+2);a++)if(a!==x||b!==y){
                trees+=state[b][a]==='|';yards+=state[b][a]==='#';
            }
        if(c==='.')return trees>=3?'|':'.';
        if(c==='|')return yards>=3?'#':'|';
        return trees&&yards?'#':'.';
    }).join(''));
    t++;
}
const all=state.join('');
console.log((all.match(/\|/g)||[]).length*(all.match(/#/g)||[]).length);
