// 2015 Day 22 Part 1: Wizard Simulator 20XX
// Original story: https://adventofcode.com/2015/day/22
// Problem: Find least mana winning a spell battle.
// Approach: Dijkstra over HP, mana, boss HP, effect timers and turn; apply effects and spell legality exactly.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const {readFileSync} = require('node:fs');
const boss = Object.fromEntries(readFileSync('input.txt','utf8').trim().split(/\r?\n/).map(line => {
    const [key,value] = line.split(':');
    return [key, Number(value)];
}));
const playerHp = process.argv[2] === undefined ? 50 : Number(process.argv[2]);
const playerMana = process.argv[3] === undefined ? 500 : Number(process.argv[3]);
const spells = [[53,4,0,-1,0],[73,2,2,-1,0],[113,0,0,0,6],[173,0,0,1,6],[229,0,0,2,5]];
function effects([hp,mana,enemy,shield,poison,recharge]) {
    return [hp,mana+(recharge?101:0),enemy-(poison?3:0),
        Math.max(0,shield-1),Math.max(0,poison-1),Math.max(0,recharge-1)];
}
class Heap {
    items = [];
    push(value) {
        const a=this.items;
        let i=a.length;
        a.push(value);
        while(i>0) {
            const p=(i-1)>>1;
            if (a[p][0] <= value[0]) break;
            a[i]=a[p];
            i=p;
        }
        a[i]=value;
    }
    pop() {
        const a=this.items;
        const first=a[0], last=a.pop();
        if(a.length) {
            let i=0;
            while(2*i+1<a.length) {
                let c=2*i+1;
                if(c+1<a.length && a[c+1][0]<a[c][0]) c++;
                if(a[c][0]>=last[0]) break;
                a[i]=a[c];
                i=c;
            }
            a[i]=last;
        }
        return first;
    }
}
function solve() {
    // Queue state is before the player's next turn; paid mana never decreases.
    const initial=[playerHp,playerMana,boss['Hit Points'],0,0,0], heap=new Heap();
    const best=new Map([[initial.join(','),0]]);
    heap.push([0,initial]);
    while(heap.items.length) {
        const [paid,s]=heap.pop();
        if(best.get(s.join(','))!==paid) continue;
        if(s[2]<=0) return paid;
        const turn=s.slice();
        if(1===2 && --turn[0]<=0) continue;
        const [hp,mana,enemy,...timers]=effects(turn);
        if(enemy<=0) return paid;
        for(const [cost,hit,heal,slot,length] of spells) {
            if(mana<cost || (slot>=0 && timers[slot])) continue;
            let next=[hp+heal,mana-cost,enemy-hit,...timers];
            if(slot>=0) next[3+slot]=length;
            if(next[2]>0) {
                next=effects(next);
                if(next[2]>0) next[0]-=Math.max(1,boss.Damage-(next[3]?7:0));
            }
            const key=next.join(','), price=paid+cost;
            if(next[0]>0 && price<(best.get(key)??Infinity)) {
                best.set(key,price);
                heap.push([price,next]);
            }
        }
    }
    return -1;
}
console.log(solve());
