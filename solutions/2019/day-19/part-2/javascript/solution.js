// 2019 Day 19 Part 2: Tractor Beam
// Original story: https://adventofcode.com/2019/day/19
// Problem: Find top-left of 100x100 fitting square.
// Approach: Track monotone beam edges by row; test opposite corner and validate fit.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const fs=require('node:fs');
function program(){return fs.readFileSync('input.txt','utf8').trim().split(',').map(BigInt);}
function run(code, inputs=[]){
  const mem=new Map(code.map((x,i)=>[BigInt(i),x]));
  let ip=0n,base=0n,read=0;const output=[];
  const get=p=>{if(p<0n)throw new Error('Negative memory address');return mem.get(p)??0n;};
  const put=(p,v)=>{if(p<0n)throw new Error('Negative memory address');mem.set(p,v);};
  const address=(k,dest=false)=>{
    const mode=get(ip)/(10n**(k+1n))%10n,v=get(ip+k);
    if(mode===0n)return v;
    if(mode===2n)return base+v;
    if(mode===1n&&!dest)return ip+k;
    throw new Error('Invalid parameter mode');
  };
  for(;;){
    const op=Number(get(ip)%100n),a=()=>get(address(1n)),b=()=>get(address(2n));
    switch(op){
      case 99:return output;
      case 1:put(address(3n,true),a()+b());ip+=4n;break;
      case 2:put(address(3n,true),a()*b());ip+=4n;break;
      case 3:if(read>=inputs.length)throw new Error('Missing Intcode input');put(address(1n,true),BigInt(inputs[read++]));ip+=2n;break;
      case 4:output.push(a());ip+=2n;break;
      case 5:ip=a()!==0n?b():ip+3n;break;
      case 6:ip=a()===0n?b():ip+3n;break;
      case 7:put(address(3n,true),BigInt(a()<b()));ip+=4n;break;
      case 8:put(address(3n,true),BigInt(a()===b()));ip+=4n;break;
      case 9:base+=a();ip+=2n;break;
      default:throw new Error('Invalid Intcode opcode '+op+' at '+ip);
    }
  }
}

const args=process.argv.slice(2);
const options={size:100,scan:50};
for(let i=0;i<args.length;i+=2){
  const k=args[i].slice(2),v=Number(args[i+1]);
  if(!Object.hasOwn(options,k)||!Number.isSafeInteger(v)||v<1)throw new Error('Invalid scan or square size');
  options[k]=v;
}
const code=program();
function affected(x,y){const out=run(code,[x,y]);if(out.length!==1||(out[0]!==0n&&out[0]!==1n))throw new Error('Invalid beam output');return Number(out[0]);}
if(PART===1){
  let answer=0;
  for(let y=0;y<options.scan;y++)for(let x=0;x<options.scan;x++)answer+=affected(x,y);
  console.log(answer);
}else{
  const n=options.size;let x=0;
  for(let y=n-1;;y++){
    // The puzzle beam endpoints advance monotonically down the rows.
    while(!affected(x,y))x++;
    if(affected(x+n-1,y-n+1)){console.log((10000n*BigInt(x)+BigInt(y-n+1)).toString());break;}
  }
}
