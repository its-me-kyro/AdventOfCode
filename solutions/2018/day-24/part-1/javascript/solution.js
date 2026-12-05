// 2018 Day 24 Part 1: Immune System Simulator 20XX
// Original story: https://adventofcode.com/2018/day/24
// Problem: Find winning army's remaining units.
// Approach: Simulate target selection by effective power and initiative; attack in initiative order.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text=require('node:fs').readFileSync('input.txt','utf8');
const pat=/^(\d+) units each with (\d+) hit points(?: \(([^)]*)\))? with an attack that does (\d+) (\w+) damage at initiative (\d+)$/;
const base=[];let side=-1;
for(const line0 of text.split(/\r?\n/)){
 const line=line0.trim();if(!line)continue;if(line.endsWith(':')){side++;continue;}
 const [,n,h,attrs,a,t,i]=line.match(pat),fx=new Map();
 for(const clause of (attrs??'').split('; '))if(clause){const [k,names]=clause.split(' to ');for(const name of names.split(', '))fx.set(name,k==='immune'?0:2);}
 base.push({side,n:+n,h:+h,a:+a,t,i:+i,fx});
}
function fight(boost){
 const u=base.map(g=>g.n),a=base.map(g=>g.a+(g.side===0?boost:0));
 const power=i=>u[i]*a[i],damage=(i,j)=>power(i)*(base[j].fx.get(base[i].t)??1);
 const ids=base.map((_,i)=>i);
 while(true){
  const left=[0,0];for(const i of ids)left[base[i].side]+=u[i];
  if(!left.every(Boolean))return left[0]?[0,left[0]]:[1,left[1]];
  const targets=new Map(),taken=new Set(),order=ids.filter(i=>u[i]).sort((i,j)=>power(j)-power(i)||base[j].i-base[i].i);
  for(const i of order){
   const best=ids.filter(j=>u[j]&&base[i].side!==base[j].side&&!taken.has(j)&&damage(i,j))
    .sort((j,k)=>damage(i,k)-damage(i,j)||power(k)-power(j)||base[k].i-base[j].i)[0];
   if(best!==undefined){targets.set(i,best);taken.add(best);}
  }
  let kills=0;
  for(const i of [...targets.keys()].sort((i,j)=>base[j].i-base[i].i)){
   const j=targets.get(i),k=Math.min(u[j],Math.floor(damage(i,j)/base[j].h));u[j]-=k;kills+=k;
  }
  if(!kills)return [-1,-1];
 }
}
if(PART===1)console.log(fight(0)[1]);else for(let b=0;;b++){const [s,n]=fight(b);if(s===0){console.log(n);break;}}
