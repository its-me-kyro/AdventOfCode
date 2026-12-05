// 2018 Day 23 Part 2: Experimental Emergency Teleportation
// Original story: https://adventofcode.com/2018/day/23
// Problem: Find point in most ranges nearest origin.
// Approach: Branch-and-bound cubes prioritized by possible bot count, minimum origin distance and size.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text=require('node:fs').readFileSync('input.txt','utf8');
class Heap{
 constructor(before){this.a=[];this.before=before;}
 push(x){const a=this.a,b=this.before;let i=a.length;a.push(x);
  while(i){const j=(i-1)>>1;if(!b(x,a[j]))break;a[i]=a[j];i=j;}a[i]=x;}
 pop(){const a=this.a,b=this.before,top=a[0],last=a.pop();if(a.length){let i=0;while(2*i+1<a.length){let j=2*i+1;if(j+1<a.length&&b(a[j+1],a[j]))j++;if(!b(a[j],last))break;a[i]=a[j];i=j;}a[i]=last;}return top;}
}

const bots=text.trim().split(/\r?\n/).map(r=>r.match(/-?\d+/g).map(Number));
if(PART===1){
 const [x,y,z,r]=bots.reduce((a,b)=>b[3]>a[3]?b:a);
 console.log(bots.filter(([a,b,c])=>Math.abs(a-x)+Math.abs(b-y)+Math.abs(c-z)<=r).length);
}else{
 const lo=[0,1,2].map(i=>Math.min(...bots.map(b=>b[i]-b[3])));
 const hi=[0,1,2].map(i=>Math.max(...bots.map(b=>b[i]+b[3])));
 let size=1;while(size<Math.max(...hi.map((h,i)=>h-lo[i]+1)))size*=2;
 const dist=(p,c,s)=>c.reduce((sum,l,i)=>sum+Math.max(l-p[i],p[i]-(l+s-1),0),0);
 const q=new Heap((a,b)=>a[0]<b[0]||(a[0]===b[0]&&(a[1]<b[1]||(a[1]===b[1]&&a[2]<b[2]))));
 function push(c,s){const count=bots.filter(b=>dist(b,c,s)<=b[3]).length;
  if(count)q.push([-count,dist([0,0,0],c,s),s,c]);}
 push(lo,size);
 while(q.a.length){const [,d,s,c]=q.pop();if(s===1){console.log(d);break;}
  const h=s/2;for(const x of [0,h])for(const y of [0,h])for(const z of [0,h])push([c[0]+x,c[1]+y,c[2]+z],h);
 }
}
