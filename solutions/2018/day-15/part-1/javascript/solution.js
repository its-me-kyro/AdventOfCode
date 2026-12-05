// 2018 Day 15 Part 1: Beverage Bandits
// Original story: https://adventofcode.com/2018/day/15
// Problem: Compute battle outcome.
// Approach: Simulate rounds in reading order; BFS move by distance and reading-order ties; attack lowest HP with ties.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;

const fs = require('fs');
const rows = fs.readFileSync('input.txt','utf8').trimEnd().split(/\r?\n/);
const w=rows[0].length, h=rows.length;
const floor=new Set(), initial=[];
for(let y=0;y<h;y++) for(let x=0;x<rows[y].length;x++){
    const c=rows[y][x], p=y*w+x;
    if('.EG'.includes(c)) floor.add(p);
    if(c==='E'||c==='G') initial.push({p,c,hp:200});
}
const around = p => [p-w, ...(p%w ? [p-1]:[]), ...(p%w<w-1 ? [p+1]:[]), p+w];
function battle(power, protect){
    const units=initial.map(u=>({...u})), held=new Map(units.map(u=>[u.p,u]));
    const left={E:units.filter(u=>u.c==='E').length,G:units.filter(u=>u.c==='G').length};
    function distances(start){
        const d=new Map([[start,0]]), q=[start];
        for(let i=0;i<q.length;i++) for(const n of around(q[i])) if(floor.has(n)&&!held.has(n)&&!d.has(n)){
            d.set(n,d.get(q[i])+1);q.push(n);
        }
        return d;
    }
    let rounds=0;
    const seen=new Set(), score=()=>rounds*units.reduce((s,u)=>s+Math.max(u.hp,0),0);
    while(left.E&&left.G){
        const state=units.map(u=>u.p+':'+u.hp).join(',');
        if(seen.has(state))return null;
        seen.add(state);
        for(const u of [...held.values()].sort((a,b)=>a.p-b.p)){
            if(u.hp<=0)continue;
            const foe=u.c==='E'?'G':'E';
            if(!left[foe])return score();
            const targets=()=>around(u.p).map(p=>held.get(p)).filter(v=>v&&v.c===foe);
            let enemies=targets();
            if(!enemies.length){
                held.delete(u.p);
                const d=distances(u.p);
                const goals=[...d.keys()].filter(p=>p!==u.p&&around(p).some(q=>held.get(q)?.c===foe)).sort((a,b)=>d.get(a)-d.get(b)||a-b);
                if(goals.length){
                    const back=distances(goals[0]);
                    u.p=around(u.p).filter(p=>back.has(p)).sort((a,b)=>back.get(a)-back.get(b)||a-b)[0];
                }
                held.set(u.p,u);
                enemies=targets();
            }
            if(enemies.length){
                enemies.sort((a,b)=>a.hp-b.hp||a.p-b.p);
                const v=enemies[0];v.hp-=u.c==='E'?power:3;
                if(v.hp<=0){
                    held.delete(v.p);left[foe]--;
                    if(protect&&foe==='E')return null;
                }
            }
        }
        rounds++;
    }
    return score();
}
let answer=null;
if(PART===1)answer=battle(3,false);
else for(let power=3;power<=200&&answer===null;power++)answer=battle(power,true);
if(answer===null) throw Error('No terminating battle under the requested conditions');
console.log(answer);
