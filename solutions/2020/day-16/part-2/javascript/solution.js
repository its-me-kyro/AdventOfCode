// 2020 Day 16 Part 2: Ticket Translation
// Original story: https://adventofcode.com/2020/day/16
// Problem: Find product of departure fields on own ticket.
// Approach: Filter valid tickets; intersect column candidates and solve bipartite assignment.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const [rules,you,near]=text.split(/\r?\n\s*\r?\n/),fields=rules.split(/\r?\n/).map(l=>{const [name,r]=l.split(': ');return [name,[...r.matchAll(/(\d+)-(\d+)/g)].map(m=>[+m[1],+m[2]])];});const parse=s=>s.split(',').map(Number),mine=parse(you.split(/\r?\n/)[1]),tickets=near.split(/\r?\n/).slice(1).map(parse),valid=(v,f)=>f[1].some(([a,b])=>v>=a&&v<=b),ok=v=>fields.some(f=>valid(v,f));if(PART===1)console.log(tickets.flat().filter(v=>!ok(v)).reduce((a,b)=>a+b,0));else{const good=[mine,...tickets.filter(t=>t.every(ok))],opts=fields.map(f=>mine.map((_,i)=>i).filter(i=>good.every(t=>valid(t[i],f)))),order=fields.map((_,i)=>i).sort((a,b)=>opts[a].length-opts[b].length),used=new Set(),assigned=[];function match(k){if(k===order.length)return true;const f=order[k];for(const i of opts[f])if(!used.has(i)){used.add(i);assigned[f]=i;if(match(k+1))return true;used.delete(i);}return false;}if(!match(0))throw Error('no field matching');console.log(fields.reduce((p,f,i)=>f[0].startsWith('departure')?p*BigInt(mine[assigned[i]]):p,1n).toString());}
