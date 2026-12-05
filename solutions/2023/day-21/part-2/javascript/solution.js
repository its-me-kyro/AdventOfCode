// 2023 Day 21 Part 2: Step Counter
// Original story: https://adventofcode.com/2023/day/21
// Problem: Count on infinite repeated tile after huge step count.
// Approach: Sample counts at target residue modulo tile period, verify stable quadratic differences before extrapolating.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('fs');
const PART=2;
const g=fs.readFileSync('input.txt','utf8').trimEnd().split(/\r?\n/);
const h=g.length,w=g[0].length;
if(g.some(r=>r.length!==w))throw Error('nonrectangular garden');
const starts=g.flatMap((r,y)=>[...r].flatMap((c,x)=>c==='S'?[[x,y]]:[]));
if(starts.length!==1)throw Error('need one start');
const [[sx,sy]]=starts;
const args=process.argv.slice(2);
if(args.length&&(args.length!==2||args[0]!=='--steps'||!/^\d+$/.test(args[1])))throw Error('use --steps N');
const target=args.length?Number(args[1]):PART===1?64:26501365;
if(!Number.isSafeInteger(target)||target<0)throw Error('bad step count');
const dirs=[[1,0],[-1,0],[0,1],[0,-1]];
if(PART===1){
 let front=new Set([sy*w+sx]);
 for(let k=0;k<target;k++){
  const next=new Set();
  for(const id of front){
   const x=id%w,y=Math.floor(id/w);
   for(const [dx,dy] of dirs){
    const a=x+dx,b=y+dy;
    if(a>=0&&a<w&&b>=0&&b<h&&g[b][a]!=='#')next.add(b*w+a);
   }
  }
  front=next;
 }
 console.log(front.size);
}else{
 const periodic=w===h&&w%2===1&&sx===(w>>1)&&sy===(h>>1);
 if(target>512&&!periodic)throw Error('large extrapolation requires a centered odd square tile');
 const mod=(a,b)=>(a%b+b)%b;
 if(dirs.every(([dx,dy])=>g[mod(sy+dy,h)][mod(sx+dx,w)]==='#')){
  console.log(Number(target===0));process.exit(0);
 }
 const residue=target%w,end=periodic?Math.min(target,residue+20*w):target,side=2*end+3,off=end+1,center=off*side+off;
 if(side*side>35000000)throw Error('exact sampling would exceed the memory guard');
 const seen=new Uint8Array(side*side);seen[center]=1;
 let front=[center],sides=0;const parity=[1,0],samples=[],diffs=[];
 for(let step=0;step<=end;step++){
  if(step===target||!front.length){console.log(parity[target%2]);process.exit(0);}
  if(periodic&&step%w===residue){
   const a=samples.length;samples.push(parity[step%2]);
   if(a>=2)diffs.push(samples[a]-2*samples[a-1]+samples[a-2]);
   const last=diffs.at(-1);
   if(sides===15&&diffs.length>=7&&diffs.slice(-7).every(d=>d===last)){
    const m=BigInt((target-step)/w);
    console.log(String(BigInt(samples[a])+m*BigInt(samples[a]-samples[a-1])+BigInt(last)*m*(m+1n)/2n));process.exit(0);
   }
  }
  const next=[];
  for(const id of front){
   const x=id%side,y=Math.floor(id/side),a=mod(sx+x-off,w),b=mod(sy+y-off,h),row=g[b];
   if(sides!==15){if(x>=off+2*w)sides|=1;if(x<=off-2*w)sides|=2;if(y>=off+2*h)sides|=4;if(y<=off-2*h)sides|=8;}
   if(!seen[id+1]&&row[(a+1)%w]!=='#'){seen[id+1]=1;next.push(id+1);}
   if(!seen[id-1]&&row[(a+w-1)%w]!=='#'){seen[id-1]=1;next.push(id-1);}
   if(!seen[id+side]&&g[(b+1)%h][a]!=='#'){seen[id+side]=1;next.push(id+side);}
   if(!seen[id-side]&&g[(b+h-1)%h][a]!=='#'){seen[id-side]=1;next.push(id-side);}
  }
  front=next;parity[(step+1)%2]+=front.length;
 }
 throw Error('quadratic growth did not stabilize during verified sampling');
}
