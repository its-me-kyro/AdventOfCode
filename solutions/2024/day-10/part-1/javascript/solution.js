// 2024 Day 10 Part 1: Hoof It
// Original story: https://adventofcode.com/2024/day/10
// Problem: Sum distinct height-nine endpoints reachable from each zero.
// Approach: DP from height nine down, union reachable endpoint sets via +1 edges.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const {readFileSync} = require('fs');
const part = 1;
const grid = readFileSync('input.txt','utf8').trim().split(/\r?\n/);
const h=grid.length,w=grid[0].length;
if(!grid.every(row=>row.length===w&&/^\d+$/.test(row))) throw Error('Invalid grid');
const memo=new Map(), dirs=[[0,1],[1,0],[0,-1],[-1,0]];
function trails(x,y){
    const k=y*w+x, z=Number(grid[y][x]);
    if(memo.has(k))return memo.get(k);
    const ends=new Set();let ways=0;
    if(z===9){ends.add(k);ways=1;}
    else for(const [dx,dy] of dirs){
        const a=x+dx,b=y+dy;
        if(a<0||a>=w||b<0||b>=h||Number(grid[b][a])!==z+1)continue;
        const [peaks,n]=trails(a,b);
        for(const end of peaks)ends.add(end);
        ways+=n;
    }
    const result=[ends,ways];memo.set(k,result);return result;
}
let score=0;
for(let y=0;y<h;y++)for(let x=0;x<w;x++)if(grid[y][x]==='0'){
    const [ends,n]=trails(x,y);score+=part===1?ends.size:n;
}
console.log(score);
