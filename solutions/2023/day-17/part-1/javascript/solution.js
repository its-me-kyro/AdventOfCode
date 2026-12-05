// 2023 Day 17 Part 1: Clumsy Crucible
// Original story: https://adventofcode.com/2023/day/17
// Problem: Find minimum heat loss under straight-run limit three.
// Approach: Dijkstra with position, direction, run length; disallow reverse and fourth straight step.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const g=require('fs').readFileSync('input.txt','utf8').trim().split(/\r?\n/);
const H=g.length,W=g[0].length,D=[[0,1],[1,0],[0,-1],[-1,0]];
if(!W || !g.every(row=>row.length===W && /^\d+$/.test(row)))throw new Error('invalid grid');
const [low,high]=PART===1?[1,3]:[4,10],heap=[];
function push(node) {
    let i=heap.length;heap.push(node);
    while(i>0) {
        const p=(i-1)>>1;
        if(heap[p][0]<=node[0])break;
        heap[i]=heap[p];i=p;
    }
    heap[i]=node;
}
function pop() {
    const top=heap[0],node=heap.pop();
    if(heap.length) {
        let i=0;
        while(2*i+1<heap.length) {
            let c=2*i+1;
            if(c+1<heap.length&&heap[c+1][0]<heap[c][0])c++;
            if(heap[c][0]>=node[0])break;
            heap[i]=heap[c];i=c;
        }
        heap[i]=node;
    }
    return top;
}
function solve() {
    const id=(y,x,d,n)=>((y*W+x)*4+d)*(high+1)+n, dist=new Map();
    push([0,0,0,-1,0]);
    while(heap.length) {
        const [cost,y,x,d,n]=pop();
        if(d!==-1&&dist.get(id(y,x,d,n))!==cost)continue;
        if(y===H-1&&x===W-1&&(d===-1||n>=low))return cost;
        for(let k=0;k<4;k++) {
            const a=y+D[k][0],b=x+D[k][1];
            if(a<0||a>=H||b<0||b>=W)continue;
            if(d!==-1&&(k===(d+2)%4||(k!==d&&n<low)))continue;
            const nn=k===d?n+1:1;
            if(nn>high)continue;
            const next=cost+Number(g[a][b]),s=id(a,b,k,nn);
            if(!dist.has(s)||next<dist.get(s)){
                dist.set(s,next);push([next,a,b,k,nn]);
            }
        }
    }
    return -1;
}
console.log(solve());
