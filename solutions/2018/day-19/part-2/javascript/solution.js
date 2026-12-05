// 2018 Day 19 Part 2: Go With The Flow
// Original story: https://adventofcode.com/2018/day/19
// Problem: Run with register zero initialized to one.
// Approach: Recognize divisor-summing loop, verify target initialization and sum divisors in O(sqrt n).
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;

const fs=require('fs');
const OPS={
    addr:[1,1,(a,b)=>a+b],addi:[1,0,(a,b)=>a+b],
    mulr:[1,1,(a,b)=>a*b],muli:[1,0,(a,b)=>a*b],
    banr:[1,1,(a,b)=>a&b],bani:[1,0,(a,b)=>a&b],
    borr:[1,1,(a,b)=>a|b],bori:[1,0,(a,b)=>a|b],
    setr:[1,0,a=>a],seti:[0,0,a=>a],
    gtir:[0,1,(a,b)=>BigInt(a>b)],gtri:[1,0,(a,b)=>BigInt(a>b)],gtrr:[1,1,(a,b)=>BigInt(a>b)],
    eqir:[0,1,(a,b)=>BigInt(a===b)],eqri:[1,0,(a,b)=>BigInt(a===b)],eqrr:[1,1,(a,b)=>BigInt(a===b)]
};
function apply(op,r,a,b,c){
    const [m,n,fn]=OPS[op];
    const index=x=>x>=0n&&x<BigInt(r.length);
    if(!index(c)||(m&&!index(a))||(n&&!index(b)))return false;
    r[Number(c)]=fn(m?r[Number(a)]:a,n?r[Number(b)]:b);return true;
}

const [head,...lines]=fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/);
const bound=Number(head.split(/\s+/)[1]);
const prog=lines.filter(line=>line.trim()).map(line=>{const [o,...args]=line.trim().split(/\s+/);return [o,...args.map(BigInt)];});
function recognize(s){
    const b=prog.slice(s,s+15);
    if(b.length!==15)return null;
    const [i,j,w,acc]=[b[0][3],b[1][3],b[2][3],b[6][3]].map(Number);
    const n=Number(b[3][1]===BigInt(w)?b[3][2]:b[3][1]);
    if(new Set([i,j,w,n,acc,bound]).size!==6||[i,j,w,n,acc,bound].some(v=>v<0||v>5))return null;
    const p=bound;
    const pattern=[
        ['seti',1,null,i],['seti',1,null,j],['mulr',i,j,w],['eqrr',w,n,w],
        ['addr',w,p,p],['addi',p,1,p],['addr',i,acc,acc],['addi',j,1,j],['gtrr',j,n,w],
        ['addr',p,w,p],['seti',s+1,null,p],['addi',i,1,i],['gtrr',i,n,w],['addr',w,p,p],['seti',s,null,p],
    ];
    for(let k=0;k<pattern.length;k++){
        const [op,a,b2,c]=b[k], [want,x,y,z]=pattern[k];
        if(op!==want||c!==BigInt(z))return null;
        const direct=a===BigInt(x)&&(y===null||b2===BigInt(y));
        const swapped=['addr','mulr','eqrr'].includes(want)&&a===BigInt(y)&&b2===BigInt(x);
        if(!direct&&!swapped)return null;
    }
    return [i,j,w,n,acc];
}
const fast=prog.map((_,i)=>recognize(i));
const r=[BigInt(PART===2),0n,0n,0n,0n,0n];
let pc=0n;
while(pc>=0n&&pc<BigInt(prog.length)){
    const s=Number(pc), opt=fast[s];
    if(opt){
        const [i,j,w,n,acc]=opt,target=r[n];
        if(target>0n){
            let total=0n;
            for(let f=1n;f*f<=target;f++)if(target%f===0n){total+=f;if(f*f!==target)total+=target/f;}
            r[acc]+=total;r[i]=r[j]=target+1n;r[w]=1n;r[bound]=pc+14n;pc+=15n;continue;
        }
    }
    r[bound]=pc;
    const [op,a,b,c]=prog[s];
    if(!apply(op,r,a,b,c))throw Error('Invalid register operand');
    pc=r[bound]+1n;
}
console.log(String(r[0]));
