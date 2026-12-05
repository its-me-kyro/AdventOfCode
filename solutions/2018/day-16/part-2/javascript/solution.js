// 2018 Day 16 Part 2: Chronal Classification
// Original story: https://adventofcode.com/2018/day/16
// Problem: Deduce opcode mapping and run program.
// Approach: Intersect candidate sets then solve one-to-one assignment and interpret.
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

const lines=fs.readFileSync('input.txt','utf8').split(/\r?\n/);
const nums=s=>[...(s.match(/-?\d+/g)||[])].map(BigInt);
const names=Object.keys(OPS), possible=names.map(()=>new Set(names)), program=[];
let count=0;
for(let i=0;i<lines.length;i++){
    const line=lines[i].trim();
    if(!line)continue;
    if(line.startsWith('Before')){
        const before=nums(line),[code,a,b,c]=nums(lines[++i]),after=nums(lines[++i]);
        const same=names.filter(op=>{const r=[...before];return apply(op,r,a,b,c)&&r.every((v,k)=>v===after[k]);});
        count+=same.length>=3;
        possible[Number(code)]=new Set(same.filter(op=>possible[Number(code)].has(op)));
    }else program.push(nums(line));
}
if(PART===1)console.log(count);
else{
    const answers=[], chosen=Array(names.length).fill(null);
    function solve(used){
        if(answers.length>1)return;
        let j=-1, options=[];
        for(let i=0;i<names.length;i++)if(!chosen[i]){
            const opts=[...possible[i]].filter(x=>!used.has(x));
            if(j===-1||opts.length<options.length){j=i;options=opts;}
        }
        if(j<0){answers.push([...chosen]);return;}
        for(const op of options){
            chosen[j]=op;used.add(op);
            solve(used);used.delete(op);chosen[j]=null;
            if(answers.length>1)break;
        }
    }
    solve(new Set());
    if(answers.length!==1)throw Error(answers.length?'Opcode mapping is ambiguous':'Inconsistent opcode samples');
    const r=[0n,0n,0n,0n];
    for(const [code,a,b,c] of program)if(!apply(answers[0][Number(code)],r,a,b,c))throw Error('Invalid register operand');
    console.log(String(r[0]));
}
