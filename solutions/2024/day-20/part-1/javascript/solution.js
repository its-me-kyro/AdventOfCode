// 2024 Day 20 Part 1: Race Condition
// Original story: https://adventofcode.com/2024/day/20
// Problem: Count shortcuts up to two steps saving threshold time.
// Approach: BFS distances from start/end; enumerate endpoints within Manhattan radius and compare total cost.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs');
const PART=1;
const flag=process.argv.indexOf('--saving');
const goal=flag<0?100:Number(process.argv[flag+1]);
if(!Number.isSafeInteger(goal))throw Error('invalid saving');
const grid=fs.readFileSync('input.txt','utf8').trimEnd().split(/\r?\n/);
const h=grid.length,w=Math.max(...grid.map(x=>x.length));
let start=-1,end=-1;
for(let r=0;r<h;r++)for(let c=0;c<grid[r].length;c++){
    if(grid[r][c]==='S')start=r*w+c;
    if(grid[r][c]==='E')end=r*w+c;
}
if(start<0||end<0)throw Error('missing endpoint');
const moves=[[0,1],[0,-1],[1,0],[-1,0]];
function bfs(src){
    const d=new Int32Array(h*w).fill(-1), q=[src];d[src]=0;
    for(let p=0;p<q.length;p++){
        const k=q[p],r=Math.floor(k/w),c=k%w;
        for(const [dr,dc] of moves){
            const y=r+dr,x=c+dc,n=y*w+x;
            if(y>=0&&y<h&&x>=0&&x<grid[y].length&&grid[y][x]!=='#'&&d[n]<0){
                d[n]=d[k]+1;q.push(n);
            }
        }
    }
    return {d,q};
}
const {d:a,q}=bfs(start),{d:b}=bfs(end);
if(a[end]<0)throw Error('no ordinary route from S to E');
const limit=PART===1?2:20,bound=a[end]-goal;
let count=0;
for(const k of q){
    if(a[k]>=bound)continue;
    const r=Math.floor(k/w),c=k%w;
    for(let dr=-limit;dr<=limit;dr++){
        const y=r+dr;if(y<0||y>=h)continue;
        const l=limit-Math.abs(dr);
        for(let dc=-l;dc<=l;dc++){
            if(!dr&&!dc)continue;
            const x=c+dc;if(x<0||x>=w)continue;
            const tail=b[y*w+x];
            if(tail>=0&&a[k]+Math.abs(dr)+Math.abs(dc)+tail<=bound)count++;
        }
    }
}
console.log(count);
