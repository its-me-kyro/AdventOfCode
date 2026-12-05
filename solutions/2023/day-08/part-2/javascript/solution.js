// 2023 Day 8 Part 2: Haunted Wasteland
// Original story: https://adventofcode.com/2023/day/8
// Problem: Find simultaneous Z-ending visits from A-ending nodes.
// Approach: Detect cycles of node/instruction states, combine valid residues via CRT; LCM only if structure permits.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const text=require("node:fs").readFileSync("input.txt","utf8");
const PART=2;
const lines=text.trim().split(/\r?\n/);
const dir=lines[0].trim();
if(!/^[LR]+$/.test(dir))throw Error('invalid instructions');
const graph=new Map();
for(const line of lines.slice(1))if(line.trim()){
 const [a,b,c]=line.match(/[A-Za-z0-9]+/g);graph.set(a,[b,c]);
}
function orbit(start,goal){
 const seen=new Map(),hits=new Set();let node=start,t=0;
 const key=()=>node+','+(t%dir.length);
 while(!seen.has(key())){
  seen.set(key(),t);if(goal(node))hits.add(t);
  node=graph.get(node)[dir[t%dir.length]==='R'?1:0];++t;
 }
 const mu=seen.get(key()),period=t-mu;
 return {mu,period,hits,res:new Set([...hits].filter(h=>h>=mu).map(h=>h%period))};
}
const mod=(a,m)=>((a%m)+m)%m;
function gcd(a,b){while(b)[a,b]=[b,a%b];return a;}
function inv(a,m){
 if(m===1n)return 0n;
 let r=m,s=a%m,x=0n,y=1n;
 while(s){const q=r/s;[r,s]=[s,r-q*s];[x,y]=[y,x-q*y];}
 return mod(x,m);
}
function answer(){
 if(PART===1){const hits=orbit('AAA',x=>x==='ZZZ').hits;return hits.values().next().value??-1;}
 const paths=[...graph.keys()].filter(n=>n.endsWith('A')).map(n=>orbit(n,x=>x.endsWith('Z')));
 if(!paths.length)throw Error('no starting nodes');
 const bound=Math.max(...paths.map(p=>p.mu));
 for(let t=0;t<bound;t++)if(paths.every(p=>t<p.mu?p.hits.has(t):p.res.has(t%p.period)))return t;
 let classes=new Set([0n]),m=1n;
 for(const path of paths){
  const p=BigInt(path.period),g=gcd(m,p),q=p/g,v=inv(m/g,q), next=new Set();
  for(const a of classes)for(const b of path.res){
   const d=BigInt(b)-a;if(d%g===0n)next.add(a+m*mod(d/g*v,q));
  }
  m*=q;classes=next;if(!classes.size)return -1;
 }
 const target=BigInt(bound);let best=null;
 for(const a of classes){
  const t=a>=target?a:a+(target-a+m-1n)/m*m;
  if(best===null||t<best)best=t;
 }
 return best??-1;
}
console.log(answer().toString());
