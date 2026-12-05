// 2024 Day 21 Part 1: Keypad Conundrum
// Original story: https://adventofcode.com/2024/day/21
// Problem: Find complexity of codes through nested robot keypads.
// Approach: Enumerate shortest valid keypad paths avoiding gaps, recursively compute cost on next directional keypad.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs');
const PART=1, flag=process.argv.indexOf('--layers');
const layers=flag<0?(PART===1?2:25):Number(process.argv[flag+1]);
if(!Number.isSafeInteger(layers)||layers<0)throw Error('invalid number of layers');
const keys='^v<>A', moves=[[-1,0],[1,0],[0,-1],[0,1]];
function table(rows,cost){
    const cells=[], idx=new Map(), keysHere=[];
    rows.forEach((row,r)=>[...row].forEach((ch,c)=>{
        if(ch!==' '){idx.set(r+','+c,cells.length); cells.push([r,c]); keysHere.push(ch);}
    }));
    const n=cells.length*5, result=new Map();
    cells.forEach((_,start)=>{
        const d=Array(n).fill(null), used=Array(n).fill(false);
        d[start*5+4]=0n;
        // These graphs have at most 55 states; linear selection avoids a heap dependency.
        while(true){
            let at=-1;
            for(let k=0;k<n;k++)if(!used[k]&&d[k]!==null&&(at<0||d[k]<d[at]))at=k;
            if(at<0)break;
            used[at]=true;
            const [r,c]=cells[Math.floor(at/5)];
            for(let m=0;m<4;m++){
                const [dr,dc]=moves[m], j=idx.get((r+dr)+','+(c+dc));
                if(j===undefined)continue;
                const to=j*5+m,value=d[at]+cost.get(keys[at%5]+keys[m]);
                if(d[to]===null||value<d[to])d[to]=value;
            }
        }
        cells.forEach((_,target)=>{
            let best=null;
            for(let last=0;last<5;last++)if(d[target*5+last]!==null){
                const v=d[target*5+last]+cost.get(keys[last]+'A');
                if(best===null||v<best)best=v;
            }
            result.set(keysHere[start]+keysHere[target],best);
        });
    });
    return result;
}
let costs=new Map();
for(const x of keys)for(const y of keys)costs.set(x+y,1n);
for(let k=0;k<layers;k++)costs=table([' ^A','<v>'],costs);
costs=table(['789','456','123',' 0A'],costs);
let total=0n;
for(const line of fs.readFileSync('input.txt','utf8').trim().split(/\s+/).filter(Boolean)){
    if(!/^[0-9]+A$/.test(line))throw Error('expected digits followed by A');
    let current='A', count=0n;
    for(const next of line){count+=costs.get(current+next);current=next;}
    total+=BigInt(line.slice(0,-1))*count;
}
console.log(total.toString());
