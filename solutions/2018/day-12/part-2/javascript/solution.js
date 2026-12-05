// 2018 Day 12 Part 2: Subterranean Sustainability
// Original story: https://adventofcode.com/2018/day/12
// Problem: Evaluate 50 billion generations.
// Approach: Detect normalized shape repetition and extrapolate displacement and score.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs'), PART=2;
const lines=fs.readFileSync('input.txt','utf8').split(/\r?\n/);
let plants=new Set([...lines[0].split(': ')[1]].flatMap((c,i)=>c==='#'?[i]:[]));
const rules=new Set(lines.slice(1).filter(s=>s.endsWith('=> #')).map(s=>s.split(' => ')[0]));
if(rules.has('.....')) throw Error('infinite plant population');
let target=process.argv[2]==='--generations'?Number(process.argv[3]):(PART===1?20:50000000000);
if(!Number.isSafeInteger(target)||target<0) throw Error('invalid generation');
let t=0;
const offsets=[-2,-1,0,1,2], seen=new Map();
while(plants.size&&t<target){
  const ordered=[...plants].sort((a,b)=>a-b), left=ordered[0];
  const shape=ordered.map(x=>x-left).join(',');
  if(seen.has(shape)){
    const [before,origin]=seen.get(shape), period=t-before;
    const cycles=Math.floor((target-t)/period);
    if(cycles){
      plants=new Set(ordered.map(x=>x+(left-origin)*cycles)); t+=period*cycles; continue;
    }
  }else seen.set(shape,[t,left]);
  const candidates=new Set(ordered.flatMap(x=>offsets.map(d=>x+d)));
  plants=new Set([...candidates].filter(x=>rules.has(offsets.map(d=>plants.has(x+d)?'#':'.').join(''))));
  ++t;
}
console.log([...plants].reduce((s,x)=>s+BigInt(x),0n).toString());
