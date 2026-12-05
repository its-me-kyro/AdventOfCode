// 2015 Day 19 Part 2: Medicine for Rudolph
// Original story: https://adventofcode.com/2015/day/19
// Problem: Find fewest substitutions from e to target.
// Approach: Search reverse rules using A* with an admissible length bound; exploit grammar structure only if verified.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
function atoms(text) {
    const seq=text.match(/[A-Z][a-z]?|e/g);
    if (!seq || seq.join('')!==text) throw new Error('Invalid token sequence: '+text);
    return seq;
}
const lines=require('node:fs').readFileSync('input.txt','utf8')
    .split(/\r?\n/).map(x=>x.trim()).filter(Boolean);
const target=atoms(lines.pop());
const unary=new Map(), binary=new Map();
function add(mapping,key,value) {
    if (!mapping.has(key)) mapping.set(key,[]);
    mapping.get(key).push(value);
}
let fresh=0;
for (const line of lines) {
    const [a,b]=line.split(/\s+=>\s+/);
    const lhs=atoms(a), rhs=atoms(b);
    if (lhs.length!==1) throw new Error('Left side must be one element');
    let head=lhs[0];
    if (rhs.length===1) {
        add(unary,rhs[0],head);
        continue;
    }
    // The fresh symbols carry the remaining suffix at zero further cost.
    let cost=1;
    for (let i=0;i<rhs.length-2;i++) {
        const suffix='#'+ ++fresh;
        add(binary,rhs[i],[suffix,head,cost]);
        head=suffix; cost=0;
    }
    add(binary,rhs.at(-2),[rhs.at(-1),head,cost]);
}
function close(cell) {
    const queue=[...cell.keys()];
    for (let i=0;i<queue.length;i++) {
        const child=queue[i];
        for (const parent of (unary.get(child)||[])) {
            const value=cell.get(child)+1;
            if (value<(cell.get(parent)??Infinity)) {
                cell.set(parent,value);
                queue.push(parent);
            }
        }
    }
}
const n=target.length;
const chart=Array.from({length:n},()=>Array.from({length:n+1},()=>new Map()));
for (let i=0;i<n;i++) {
    chart[i][i+1].set(target[i],0);
    close(chart[i][i+1]);
}
for (let width=2;width<=n;width++) for (let lo=0;lo+width<=n;lo++) {
    const hi=lo+width, cell=chart[lo][hi];
    for (let k=lo+1;k<hi;k++) {
        const right=chart[k][hi];
        if (!right.size) continue;
        for (const [first,c1] of chart[lo][k]) for (const [second,parent,cost] of (binary.get(first)||[])) {
            if (!right.has(second)) continue;
            const value=c1+right.get(second)+cost;
            if (value<(cell.get(parent)??Infinity)) cell.set(parent,value);
        }
    }
    close(cell);
}
if (!chart[0][n].has('e')) throw new Error('Target unreachable from e');
console.log(chart[0][n].get('e'));
