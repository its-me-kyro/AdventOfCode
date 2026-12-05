// 2019 Day 17 Part 2: Set and Forget
// Original story: https://adventofcode.com/2019/day/17
// Problem: Collect dust after movement program.
// Approach: Trace route, backtrack compression into main and A/B/C routines with length limits, feed VM.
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

const code=program(),grid=run(code).map(n=>String.fromCharCode(Number(n))).join('').split('\n');
const dirs=[[0,-1],[1,0],[0,1],[-1,0]],id=(x,y)=>x+','+y;
const move=(p,d)=>[p[0]+dirs[d][0],p[1]+dirs[d][1]];
const s=new Set();let start,heading;
for(let y=0;y<grid.length;y++)for(let x=0;x<grid[y].length;x++){
  const c=grid[y][x];
  if(c==='#'||'^>v<'.includes(c))s.add(id(x,y));
  if('^>v<'.includes(c)){start=[x,y];heading='^>v<'.indexOf(c);}
}
const has=p=>s.has(id(...p));
if(PART===1){
  let total=0;
  for(const p of s){const q=p.split(',').map(Number);if(dirs.every((_,i)=>has(move(q,i))))total+=q[0]*q[1];}
  console.log(total);
}else{
  function compress(route){
    const failed=new Set();
    function rec(i,f,main){
      if(i===route.length)return [main,f];
      if(main.length===10)return null;
      const key=JSON.stringify([i,f,main.length]);if(failed.has(key))return null;
      for(let j=0;j<f.length;j++)if(f[j].every((c,k)=>c===route[i+k])){
        const z=rec(i+f[j].length,f,[...main,'ABC'[j]]);if(z)return z;
      }
      if(f.length<3)for(let j=i+1;j<=route.length;j++){
        const a=route.slice(i,j);if(a.join(',').length>20)break;
        const z=rec(j,[...f,a],[...main,'ABC'[f.length]]);if(z)return z;
      }
      failed.add(key);return null;
    }
    return rec(0,[],[]);
  }
  function search(p,d,seen,route){
    if(seen.size===s.size&&route.length){const z=compress(route);if(z)return z;}
    if(route.length===50)return null;
    for(const [turn,k] of [['L',3],['R',1]]){
      const nd=(d+k)%4;let q=p,n=0;
      const next=new Set(seen), choices=[];
      while(has(move(q,nd))){
        q=move(q,nd);n++;next.add(id(...q));
        if(next.size===s.size||[1,3].some(t=>has(move(q,(nd+t)%4))))choices.push([q,n,new Set(next)]);
      }
      for(const [v,len,u] of choices.reverse()){
        const z=search(v,nd,u,[...route,turn+','+len]);if(z)return z;
      }
    }
    return null;
  }
  if(!start)throw new Error('No robot start');
  const result=search(start,heading,new Set([id(...start)]),[]);
  if(!result)throw new Error('No compressible scaffold traversal');
  const [main,f]=result;while(f.length<3)f.push(f[0]);
  const text=[main.join(','),...f.map(a=>a.join(',')),'n',''].join('\n');
  code[0]=2n;const out=run(code,[...text].map(c=>c.charCodeAt(0)));
  if(!out.length||out.at(-1)<=255n)throw new Error('Vacuum robot did not report dust');
  console.log(out.at(-1).toString());
}
