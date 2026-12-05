// 2024 Day 9 Part 1: Disk Fragmenter
// Original story: https://adventofcode.com/2024/day/9
// Problem: Find checksum after moving individual blocks left.
// Approach: Expand disk runs, two pointers swap rightmost file block into leftmost gap.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const digits=[...require('node:fs').readFileSync('input.txt','utf8').trim()].map(Number);
const files=[],gaps=[];let p=0;
digits.forEach((n,i)=>{if(i%2===0)files.push([p,n]);else if(n){
 const last=gaps.at(-1);if(last&&last[0]+last[1]===p)last[1]+=n;else gaps.push([p,n]);
}p+=n;});
let answer=0n;
if(PART===1){
 const disk=new Int32Array(p).fill(-1);
 files.forEach(([start,n],i)=>disk.fill(i,start,start+n));
 let l=0,r=disk.length-1;
 while(l<r){
  if(disk[l]>=0)l++;
  else if(disk[r]<0)r--;
  else{disk[l++]=disk[r];disk[r--]=-1;}
 }
 for(let i=0;i<disk.length;i++)if(disk[i]>=0)answer+=BigInt(i)*BigInt(disk[i]);
}else{
 const qs=Array.from({length:10},()=>[]);
 function push(q,v){
  let i=q.length;q.push(v);
  while(i){const j=(i-1)>>1;if(q[j][0]<=v[0])break;q[i]=q[j];i=j;}q[i]=v;
 }
 function pop(q){
  const top=q[0],tail=q.pop();if(q.length){
   let i=0;
   for(let j=1;j<q.length;j=i*2+1){
    if(j+1<q.length&&q[j+1][0]<q[j][0])j++;
    if(q[j][0]>=tail[0])break;q[i]=q[j];i=j;
   }q[i]=tail;
  }return top;
 }
 function publish(i){const [start,n]=gaps[i];for(let k=1;k<=Math.min(n,9);k++)push(qs[k],[start,i]);}
 gaps.forEach((_,i)=>publish(i));
 for(let f=files.length-1;f>=0;f--){
  const [start,n]=files[f];if(n===0)continue;const q=qs[n];
  while(q.length&&(gaps[q[0][1]][0]!==q[0][0]||gaps[q[0][1]][1]<n))pop(q);
  if(q.length&&q[0][0]<start){const [a,i]=pop(q);files[f][0]=a;gaps[i][0]+=n;gaps[i][1]-=n;publish(i);}
 }
 files.forEach(([start,n],i)=>{const m=BigInt(n);answer+=BigInt(i)*(BigInt(start)*m+m*(m-1n)/2n);});
}
console.log(answer.toString());
