// 2024 Day 17 Part 2: Chronospatial Computer
// Original story: https://adventofcode.com/2024/day/17
// Problem: Find smallest A reproducing program output.
// Approach: Analyze loop's base-eight output structure; build A from suffix matches and verify full execution.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const fs=require("node:fs"), text=fs.readFileSync("input.txt","utf8");
const [a0,b0,c0]=["A","B","C"].map(k=>BigInt(text.match(new RegExp("Register "+k+":\\s*(\\d+)"))[1]));
const program=text.match(/Program:\s*([\d, \t]+)/)[1].split(",").map(x=>{if(!x.trim())throw Error("invalid program");return Number(x);});
if(program.length%2||program.some(x=>!Number.isInteger(x)||x<0||x>7))throw Error("invalid program");
function run(a,maximum=Infinity){
  let b=b0,c=c0,ip=0; const output=[],seen=new Set();
  const divide=(x,k)=>k>=BigInt(x.toString(2).length)?0n:x>>k;
  while(ip>=0&&ip<program.length){
    const state=[ip,a,b,c].join(",");if(seen.has(state))throw Error("program does not halt");seen.add(state);
    const op=program[ip],o=program[ip+1];
    if(o===undefined)throw Error("incomplete instruction");
    let combo;
    if([0,2,5,6,7].includes(op)){if(o===7)throw Error("reserved combo operand");combo=[0n,1n,2n,3n,a,b,c][o];}
    if(op===0)a=divide(a,combo);
    else if(op===1)b^=BigInt(o);
    else if(op===2)b=combo%8n;
    else if(op===3&&a!==0n){ip=o;continue;}
    else if(op===4)b^=c;
    else if(op===5){output.push(Number(combo%8n));if(output.length>maximum)return output;}
    else if(op===6)b=divide(a,combo);
    else if(op===7)c=divide(a,combo);
    ip+=2;
  }
  return output;
}
function validate(){
  let jumps=0,outs=0,adv=0,ready=new Set();
  for(let i=0;i<program.length;i+=2){
    const op=program[i],o=program[i+1],read=new Set();
    if(op===3){jumps++;if(i!==program.length-2||o!==0)throw Error("unsupported loop");}
    if(op===5)outs++;
    if(op===0){adv++;if(o!==3)throw Error("unsupported divide");}
    if([0,2,5,6,7].includes(op)){
      if(o===7)throw Error("reserved combo operand");
      if(o===5||o===6)read.add(o);
    }
    if(op===1||op===4)read.add(5);
    if(op===4)read.add(6);
    for(const q of read)if(!ready.has(q))throw Error("loop carries B or C");
    if([1,2,4,6].includes(op))ready.add(5);
    if(op===7)ready.add(6);
  }
  if(jumps!==1||outs!==1||adv!==1)throw Error("unsupported loop");
}
const equals=(a,b)=>a.length===b.length&&a.every((x,i)=>x===b[i]);
if(PART===1)console.log(run(a0).join(","));
else{
  validate();
  let candidates=[0n];
  for(let k=program.length-1;k>=0&&candidates.length;k--){
    const target=program.slice(k),next=[];
    for(const p of candidates)for(let d=0n;d<8n;d++){
      const x=8n*p+d;
      if(equals(run(x,target.length),target))next.push(x);
    }
    candidates=next;
  }
  if(!candidates.length)throw Error("no quine");
  const result=candidates.reduce((a,b)=>a<b?a:b);
  if(!equals(run(result),program))throw Error("quine verification failed");
  console.log(String(result));
}
