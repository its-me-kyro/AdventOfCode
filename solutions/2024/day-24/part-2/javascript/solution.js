// 2024 Day 24 Part 2: Crossed Wires
// Original story: https://adventofcode.com/2024/day/24
// Problem: Find four swapped output pairs in ripple-carry adder.
// Approach: Trace expected XOR/AND/OR full-adder structure, search candidate output swaps and validate arithmetic across inputs.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const fs = require('node:fs');

function read(text) {
  const init = new Map(), gates = new Map();
  for (const line of text.split(/\r?\n/)) {
    if (!line.trim()) continue;
    let m = /^\s*(\w+)\s*:\s*([01])\s*$/.exec(line);
    if (m) {
      if (init.has(m[1]) || gates.has(m[1])) throw Error('duplicate driver: '+m[1]);
      init.set(m[1],Number(m[2]));
    } else {
      m = /^\s*(\w+)\s+(AND|OR|XOR)\s+(\w+)\s*->\s*(\w+)\s*$/.exec(line);
      if (!m) throw Error('invalid gate: '+line);
      if (init.has(m[4]) || gates.has(m[4])) throw Error('duplicate driver: '+m[4]);
      gates.set(m[4],m.slice(1,4));
    }
  }
  return [init,gates];
}
function bits(names,prefix) {
  const d=new Map();
  for(const name of names) if(name.startsWith(prefix)) {
    if(!/^\d+$/.test(name.slice(1))) {
      continue;
    }
    const i=Number(name.slice(1));
    if(!Number.isSafeInteger(i)||i>100000||d.has(i)) throw Error('invalid/duplicate logical bit');
    d.set(i,name);
  }
  return d;
}
function evaluate(init,gates) {
  const values=new Map(init), pending=new Map(gates);
  while(pending.size) {
    let progressed=false;
    for(const [w,[a,o,b]] of pending) if(values.has(a)&&values.has(b)) {
      const x=values.get(a),y=values.get(b);
      values.set(w,o==='AND'?x&y:o==='OR'?x|y:x^y);
      pending.delete(w); progressed=true;
    }
    if(!progressed) throw Error('circuit has a cycle or a missing wire');
  }
  return values;
}
function repair(init,gates,budget) {
  const names=[...gates.keys()], N=names.length, ids=new Map(names.map((w,i)=>[w,i]));
  function numbered(d,size) {
    if(d.size!==size) throw Error('non-contiguous adder bit indices');
    return Array.from({length:size},(_,i)=>{
      if(!d.has(i)) throw Error('non-contiguous adder bit indices');
      return d.get(i);
    });
  }
  const X=bits(init.keys(),'x'),Y=bits(init.keys(),'y'),Z=bits(gates.keys(),'z'),n=X.size;
  if(!n||N!==5*n-3) throw Error('not a canonical ripple-carry adder');
  const x=numbered(X,n),y=numbered(Y,n),z=numbered(Z,n+1).map(w=>ids.get(w));
  const lookup=new Map();
  const key=(o,a,b)=>o+' '+(a<b?a+' '+b:b+' '+a);
  for(const [w,[a,o,b]] of gates) {
    const k=key(o,a,b);
    if(lookup.has(k)) throw Error('duplicate commutative gate');
    lookup.set(k,ids.get(w));
  }
  const p=x.map((a,i)=>lookup.get(key('XOR',a,y[i]))),g=x.map((a,i)=>lookup.get(key('AND',a,y[i])));
  if([...p,...g].some(x=>x===undefined)) throw Error('missing input half-adder');
  const pairs=[],ors=[];
  for(const [w,[a,op,b]] of gates) if(ids.has(a)&&ids.has(b)&&a!==b) {
    if(op==='XOR'&&lookup.has(key('AND',a,b))) pairs.push([ids.get(a),ids.get(b),ids.get(w),lookup.get(key('AND',a,b))]);
    else if(op==='OR') ors.push([ids.get(a),ids.get(b),ids.get(w)]);
  }
  if(pairs.length!==n-1||ors.length!==n-1) throw Error('unsupported adder gate structure');
  const partner=new Int32Array(N).fill(-1),used=new Uint8Array(N),trail=[];
  let swaps=0,best=budget+1,answer=null,ambiguous=false,nodes=0;
  function bind(a,b) {
    if(partner[a]!==-1) return partner[a]===b;
    if(partner[b]!==-1) return false;
    if(a!==b) {
      if(swaps>=budget||swaps>=best)return false;
      swaps++;
    }
    partner[a]=b;partner[b]=a;
    trail.push([a,b]);
    return true;
  }
  function rollback(mark) {
    while(trail.length>mark) {
      const [a,b]=trail.pop();
      partner[a]=partner[b]=-1;
      if(a!==b) swaps--;
    }
  }
  function verify() {
    const fixed=new Map(names.map((w,i)=>[names[partner[i]],gates.get(w)]));
    const mask=(1n<<BigInt(n))-1n;
    const tests=[[0n,0n],[mask,0n],[0n,mask],[mask,1n],[mask,mask]];
    for(let i=0;i<n;i++) {
      const bit=1n<<BigInt(i);
      tests.push([bit,bit],[(bit<<1n)-1n,1n]);
    }
    let rng=2424n;
    for(let i=0;i<20;i++) {
      rng=(rng*6364136223846793005n+1n)&mask;
      const a=rng;
      rng=(rng*6364136223846793005n+1n)&mask;
      tests.push([a,rng]);
    }
    for(const [a,b] of tests) {
      const v=new Map(init);
      for(let i=0;i<n;i++) { const j=BigInt(i); v.set(x[i],Number(a>>j&1n));v.set(y[i],Number(b>>j&1n)); }
      let values;
      try { values=evaluate(v,fixed); } catch { return false; }
      let number=0n;
      z.forEach((w,i)=>number|=BigInt(values.get(names[w]))<<BigInt(i));
      if(number!==a+b) return false;
    }
    return true;
  }
  const cost=(a,b)=>Number((partner[a]>=0?partner[a]:a)!==b);
  function walk(i,carry) {
    if(++nodes>2000000)throw Error('repair search limit exceeded');
    if(swaps>best)return;
    if(i===n) {
      const mark=trail.length;
      if(bind(carry,z[n])&&swaps<=best&&partner.every(p=>p>=0)) {
        const found=names.filter((w,j)=>j!==partner[j]).sort().join(',');
        if((swaps<best||(found!==answer&&!ambiguous))&&verify()) {
          if(swaps<best) {best=swaps; answer=found; ambiguous=false;}
          else if(found!==answer) ambiguous=true;
        }
      }
      rollback(mark);
      return;
    }
    if(ambiguous&&swaps>=best)return;
    const here=[];
    for(const [a,b,c,h] of pairs) if(!used[c]) {
      here.push([cost(p[i],a)+cost(carry,b)+cost(c,z[i]),a,b,c,h],
                [cost(p[i],b)+cost(carry,a)+cost(c,z[i]),b,a,c,h]);
    }
    here.sort((a,b)=>a[0]-b[0]);
    for(const [_,u,v,c,h] of here) {
      const mark=trail.length;
      if(bind(p[i],u)&&bind(carry,v)&&bind(c,z[i])) {
        used[c]=1;
        const joins=[];
        for(const [a,b,o] of ors) if(!used[o]) {
          joins.push([cost(g[i],a)+cost(h,b),a,b,o],[cost(g[i],b)+cost(h,a),b,a,o]);
        }
        joins.sort((a,b)=>a[0]-b[0]);
        for(const [_,q,r,o] of joins) {
          const mid=trail.length;
          if(bind(g[i],q)&&bind(h,r)) {
            used[o]=1;walk(i+1,o);used[o]=0;
          }
          rollback(mid);
        }
        used[c]=0;
      }
      rollback(mark);
    }
  }
  if(bind(p[0],z[0]))walk(1,g[0]);
  if(answer===null||ambiguous||best!==budget)throw Error('no unique minimal repair with the requested number of swaps');
  return answer;
}
const [init,gates]=read(fs.readFileSync('input.txt','utf8'));
if(PART===1) {
  const v=evaluate(init,gates);
  let n=0n;
  for(const [i,w] of bits(v.keys(),'z')) n|=BigInt(v.get(w))<<BigInt(i);
  console.log(n.toString());
} else {
  const a=process.argv.slice(2);
  const budget=a.length===0?4:a.length===2&&a[0]==='--swaps'&&/^[0-4]$/.test(a[1])?Number(a[1]):-1;
  if(budget<0)throw Error('use --swaps 0..4');
  console.log(repair(init,gates,budget));
}
