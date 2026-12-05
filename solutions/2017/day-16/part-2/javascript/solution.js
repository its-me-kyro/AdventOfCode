// 2017 Day 16 Part 2: Permutation Promenade
// Original story: https://adventofcode.com/2017/day/16
// Problem: Dance one billion times.
// Approach: Detect arrangement cycle or exponentiate commuting position and label permutations.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const fs=require('node:fs');
const args=process.argv.slice(2), opt=(name,fallback)=>args.includes(name)?Number(args[args.indexOf(name)+1]):fallback;
const n=opt('--size',16), rounds=opt('--rounds',PART===1?1:1000000000), identity=()=>Array.from({length:n},(_,i)=>i);
let positions=identity(), labels=identity();
for(const m of fs.readFileSync('input.txt','utf8').trim().split(',')){
 if(!m)continue;
 const t=m[0], x=m.slice(1);
 if(t==='s'){const k=Number(x)%n; if(k)positions=positions.slice(-k).concat(positions.slice(0,-k));}
 else if(t==='x'){const [a,b]=x.split('/').map(Number); [positions[a],positions[b]]=[positions[b],positions[a]];}
 else {const [a,b]=x.split('/').map(c=>c.charCodeAt(0)-97);labels=labels.map(i=>i===a?b:i===b?a:i);}
}
function power(p,k){let out=identity(); while(k){if(k%2)out=p.map(i=>out[i]);p=p.map(i=>p[i]);k=Math.floor(k/2);}return out;}
const p=power(positions,rounds), l=power(labels,rounds);
console.log(p.map(i=>String.fromCharCode(97+l[i])).join(''));
