// 2024 Day 23 Part 1: LAN Party
// Original story: https://adventofcode.com/2024/day/23
// Problem: Count triangles containing a t-prefixed computer.
// Approach: Intersect neighbor sets for ordered edges, count each triangle once.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs');
const PART=1;
const adj=new Map(), intersection=(a,b)=>new Set([...a].filter(x=>b.has(x)));
for(const row of fs.readFileSync('input.txt','utf8').trim().split(/\s+/).filter(Boolean)){
    const p=row.split('-');
    if(p.length!==2||!p[0]||!p[1])throw Error('invalid edge');
    const [a,b]=p;
    if(!adj.has(a))adj.set(a,new Set());
    if(!adj.has(b))adj.set(b,new Set());
    if(a!==b){adj.get(a).add(b);adj.get(b).add(a);}
}
const names=[...adj.keys()].sort();
if(PART===1){
    let count=0;
    for(const a of names)for(const b of adj.get(a))if(b>a)
        for(const c of intersection(adj.get(a),adj.get(b)))if(c>b&&[a,b,c].some(x=>x.startsWith('t')))count++;
    console.log(count);
}else{
    let best=[];
    function earlier(a,b){
        for(let i=0;i<a.length;i++)if(a[i]!==b[i])return a[i]<b[i];
        return false;
    }
    function search(clique,possible,rejected){
        if(clique.length+possible.size<best.length)return;
        if(!possible.size&&!rejected.size){
            const p=clique.slice().sort();
            if(p.length>best.length||p.length===best.length&&earlier(p,best))best=p;
            return;
        }
        let pivot=null, highest=-1;
        for(const v of [...possible,...rejected]){
            const s=intersection(possible,adj.get(v)).size;
            if(s>highest){highest=s;pivot=v;}
        }
        for(const v of [...possible].filter(x=>pivot===null||!adj.get(pivot).has(x)).sort()){
            search([...clique,v],intersection(possible,adj.get(v)),intersection(rejected,adj.get(v)));
            possible.delete(v);rejected.add(v);
        }
    }
    search([],new Set(names),new Set());
    console.log(best.join(','));
}
