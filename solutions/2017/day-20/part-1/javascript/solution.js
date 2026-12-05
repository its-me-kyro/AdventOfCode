// 2017 Day 20 Part 1: Particle Swarm
// Original story: https://adventofcode.com/2017/day/20
// Problem: Find particle staying closest in long run.
// Approach: Compare eventual Manhattan polynomial coefficients derived from acceleration, velocity and position.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('node:fs');
const PART = 1;
const particles = fs.readFileSync('input.txt', 'utf8').trim().split(/\r?\n/).filter(Boolean).map(row => row.match(/-?\d+/g).map(BigInt));
const cmp = (a,b) => a < b ? -1 : a > b ? 1 : 0;
function coefficients(p) {
  const total = [0n,0n,0n];
  for (let k=0;k<3;k++) {
    const a=p[k+6], v=p[k+3], x=p[k];
    const c=[a,a+2n*v,2n*x], sign=(c.find(x=>x!==0n)??0n)<0n?-1n:1n;
    for(let i=0;i<3;i++)total[i]+=c[i]*sign;
  }
  return total;
}
function isqrt(n) {
  if(n<2n)return n;
  let x=1n<<BigInt(Math.ceil(n.toString(2).length/2));
  while(true){const y=(x+n/x)/2n;if(y>=x)return x;x=y;}
}
function times(a,b,c) {
  if(!a){
    if(!b)return c?new Set():null;
    return (-c)%b===0n && (-c)/b>=1n ? new Set([(-c)/b]) : new Set();
  }
  const d=b*b-4n*a*c;
  if(d<0n)return new Set();
  const s=isqrt(d);
  if(s*s!==d)return new Set();
  const den=2n*a;
  return new Set([-b+s,-b-s].filter(n=>n%den===0n && n/den>=1n).map(n=>n/den));
}
if(PART===1){
  const ranks=particles.map(coefficients);
  let best=0;
  for(let i=1;i<ranks.length;i++)if((cmp(ranks[i][0],ranks[best][0])||cmp(ranks[i][1],ranks[best][1])||cmp(ranks[i][2],ranks[best][2]))<0)best=i;
  console.log(best);
}else{
  const events=new Map();
  for(let i=0;i<particles.length;i++)for(let j=i+1;j<particles.length;j++){
    const p=particles[i],q=particles[j];let valid=null;
    for(let k=0;k<3;k++){
      const a=p[k+6]-q[k+6],v=p[k+3]-q[k+3],x=p[k]-q[k];
      const axis=times(a,a+2n*v,2n*x);
      if(axis!==null){valid=valid===null?axis:new Set([...valid].filter(t=>axis.has(t)));if(!valid.size)break;}
    }
    for(const t of valid??[1n]){if(!events.has(t))events.set(t,[]);events.get(t).push([i,j]);}
  }
  const alive=new Set(particles.keys());
  for(const t of [...events.keys()].sort(cmp)){
    const remove=new Set();
    for(const [i,j] of events.get(t))if(alive.has(i)&&alive.has(j)){remove.add(i);remove.add(j);}
    for(const i of remove)alive.delete(i);
  }
  console.log(alive.size);
}
