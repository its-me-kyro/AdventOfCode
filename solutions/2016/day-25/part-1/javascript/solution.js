// 2016 Day 25 Part 1: Clock Signal
// Original story: https://adventofcode.com/2016/day/25
// Problem: Find smallest a that outputs alternating zero and one indefinitely.
// Approach: Interpret assembunny including out; reject wrong output and detect repeated machine state with alternating phase.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("node:fs");
const source=fs.readFileSync("input.txt","utf8").trim().split(/\r?\n/)
  .filter(x=>x.trim()).map(x=>x.trim().split(/\s+/));
function run(initial,clock=false) {
  const code=source.map(x=>[...x]), reg={a:initial,b:0n,c:0n,d:0n};
  const has=x=>Object.hasOwn(reg,x), val=x=>has(x)?reg[x]:BigInt(x);
  let pc=0,phase=0n,emitted=0;
  const seen=new Map(), mutable=code.some(x=>x[0]==="tgl");
  while(pc>=0&&pc<code.length) {
    if(clock) {
      const state=[pc,phase,reg.a,reg.b,reg.c,reg.d,mutable?code.map(z=>z[0]).join("/"):""].join(",");
      if(seen.has(state)) return emitted>seen.get(state);
      seen.set(state,emitted);
    }
    // Optimize only current, non-aliased, strictly descending finite loops.
    if(pc+5<code.length) {
      const [a,b,c,d,e,f]=code.slice(pc,pc+6);
      if(a.length===3&&b.length===2&&c.length===2&&d.length===3&&e.length===2&&f.length===3
         && a[0]==="cpy"&&b[0]==="inc"&&c[0]==="dec"&&d[0]==="jnz"&&e[0]==="dec"&&f[0]==="jnz"
         && a[2]===c[1]&&c[1]===d[1]&&e[1]===f[1]&&d[2]==="-2"&&f[2]==="-5") {
        const src=a[1],tmp=a[2],acc=b[1],outer=e[1], targets=[tmp,acc,outer];
        if(targets.every(has)&&new Set(targets).size===3&&!targets.includes(src)) {
          const x=val(src);
          if(x>0n&&reg[outer]>0n) {
            reg[acc]+=x*reg[outer];reg[tmp]=reg[outer]=0n;pc+=6;continue;
          }
        }
      }
    }
    if(pc+2<code.length) {
      const [a,b,c]=code.slice(pc,pc+3), acc=a[1], tmp=b[1];
      if(a.length===2&&b.length===2&&c.length===3&&a[0]==="inc"&&b[0]==="dec"
         &&c[0]==="jnz"&&c[1]===tmp&&c[2]==="-2"&&acc!==tmp&&has(acc)&&has(tmp)&&reg[tmp]>0n) {
        reg[acc]+=reg[tmp];reg[tmp]=0n;pc+=3;continue;
      }
    }
    const [op,x,y]=code[pc];
    if(op==="cpy"&&has(y)) reg[y]=val(x);
    else if(op==="inc"&&has(x)) reg[x]++;
    else if(op==="dec"&&has(x)) reg[x]--;
    else if(op==="jnz"&&val(x)!==0n) {pc+=Number(val(y));continue;}
    else if(op==="tgl") {
      const target=pc+Number(val(x));
      if(target>=0&&target<code.length) {
        const inst=code[target];
        inst[0]=inst.length===2?(inst[0]==="inc"?"dec":"inc"):(inst[0]==="jnz"?"cpy":"jnz");
      }
    } else if(op==="out"&&clock) {
      if(val(x)!==phase) return false;
      phase^=1n;emitted++;
    }
    pc++;
  }
  return clock?false:reg.a;
}
for(let a=1n;;a++) if(run(a,true)) {console.log(a.toString());break;}
