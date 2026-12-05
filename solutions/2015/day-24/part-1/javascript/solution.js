// 2015 Day 24 Part 1: It Hangs in the Balance
// Original story: https://adventofcode.com/2015/day/24
// Problem: Find smallest first group and then least product in a three-way equal partition.
// Approach: Enumerate target-sum subsets in increasing size/product and verify remaining groups recursively.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs = require('node:fs');
const ss = fs.readFileSync('input.txt','utf8').trim();
const w = ss ? ss.split(/\s+/).map(Number).sort((a,b)=>b-a) : [];
const groups = 3, n = w.length;
const prefix = [0];
for (const x of w) {
    if (!Number.isSafeInteger(x) || x <= 0) throw new Error('Invalid weight');
    prefix.push(prefix.at(-1)+x);
}
if (!n || !Number.isSafeInteger(prefix[n]) || prefix[n]%groups) throw new Error('Invalid total weight');
const target = prefix[n]/groups;
const full = (1n << BigInt(n))-1n;
const bits = w.map((_,i)=>1n << BigInt(i));
const index = new Map(bits.map((b,i)=>[b,i]));
const memo = Array.from({length:groups},()=>new Map());
function feasible(mask,g) {
    if (g===1) return true;
    if (memo[g].has(mask)) return memo[g].get(mask);
    const first = mask & -mask;
    function choose(available,need,selected) {
        if (need===0) return feasible(mask ^ selected,g-1);
        while (available!==0n) {
            const bit = available & -available;
            available ^= bit;
            const x = w[index.get(bit)];
            if (x<=need && choose(available,need-x,selected|bit)) return true;
        }
        return false;
    }
    const result = choose(mask^first,target-w[index.get(first)],first);
    memo[g].set(mask,result);
    return result;
}
function optimum(size) {
    let best = null;
    function visit(i,left,need,mask,product) {
        if (best!==null && product>=best) return;
        if (!left) {
            if (need===0 && feasible(full^mask,groups-1)) best=product;
            return;
        }
        if (n-i<left || need>prefix[i+left]-prefix[i] || need<prefix[n]-prefix[n-left]) return;
        for (let j=i;j<=n-left;j++) {
            if (w[j]<=need) visit(j+1,left-1,need-w[j],mask|bits[j],product*BigInt(w[j]));
        }
    }
    visit(0,size,target,0n,1n);
    return best;
}
let answer = null;
for (let size=1;size<=Math.floor(n/groups);size++) {
    answer = optimum(size);
    if (answer!==null) break;
}
if (answer===null) throw new Error('No equal partition');
console.log(answer.toString());
