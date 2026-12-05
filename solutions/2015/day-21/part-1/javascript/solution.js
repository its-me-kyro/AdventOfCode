// 2015 Day 21 Part 1: RPG Simulator 20XX
// Original story: https://adventofcode.com/2015/day/21
// Problem: Find cheapest equipment set defeating boss.
// Approach: Enumerate legal gear and compare turns to kill using max(1, attack-defense).
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const {readFileSync} = require('node:fs');
const boss = Object.fromEntries(readFileSync('input.txt','utf8').trim().split(/\r?\n/).map(line => {
    const [key,value] = line.split(':');
    return [key, Number(value)];
}));
const weapons = [[8,4],[10,5],[25,6],[40,7],[74,8]].map(([c,d]) => [c,d,0]);
const armor = [0,13,31,53,75,102].map((c,a) => [c,0,a]);
const rings = [[25,1,0],[50,2,0],[100,3,0],[20,0,1],[40,0,2],[80,0,3]];
const choices = [[]];
for (let i=0; i<rings.length; i++) {
    choices.push([rings[i]]);
    for (let j=i+1; j<rings.length; j++) choices.push([rings[i],rings[j]]);
}
const costs = [];
for (const w of weapons) for (const a of armor) for (const r of choices) {
    const [cost, damage, defense] = [w,a,...r].reduce(
        (sum, item) => sum.map((n,i) => n + item[i]), [0,0,0]);
    const toWin = Math.ceil(boss['Hit Points'] / Math.max(1,damage-boss.Armor));
    const toLose = Math.ceil(100 / Math.max(1,boss.Damage-defense));
    if ((toWin <= toLose) === (1 === 1)) costs.push(cost);
}
if (!costs.length) throw Error('No loadout meets the requested outcome');
console.log((1 === 1 ? Math.min : Math.max)(...costs));
