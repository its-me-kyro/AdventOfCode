// 2018 Day 22 Part 2: Mode Maze
// Original story: https://adventofcode.com/2018/day/22
// Problem: Find shortest rescue time using equipment restrictions.
// Approach: Dijkstra/A* on coordinate and tool, switch cost seven and movement cost one.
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

const [depth,tx,ty]=text.match(/\d+/g).map(Number), g=[];
function region(x,y){
 const h=g.length,w=h?g[0].length:0;
 if(y>=h||x>=w){
  const nw=x<w?w:Math.max(1,2*w,x+1),nh=y<h?h:Math.max(1,2*h,y+1);
  for(const row of g)row.length=nw;
  while(g.length<nh)g.push(new Array(nw));
  for(let yy=0;yy<nh;yy++)for(let xx=yy<h?w:0;xx<nw;xx++){
   const v=(xx===0&&yy===0)||(xx===tx&&yy===ty)?0:yy===0?xx*16807:xx===0?yy*48271:g[yy][xx-1]*g[yy-1][xx];
   g[yy][xx]=(v+depth)%20183;
  }
 }
 return g[y][x]%3;
}
if(PART===1){region(tx,ty);let risk=0;for(let y=0;y<=ty;y++)for(let x=0;x<=tx;x++)risk+=g[y][x]%3;console.log(risk);}
else{
 const torch=1,dist=new Map(),q=new Heap((a,b)=>a[0]<b[0]);
 if(region(0,0)===torch||region(tx,ty)===torch)throw Error('torch forbidden at start or goal');
 function relax(x,y,t,c){const k=[x,y,t].join(',');
  if(c<(dist.get(k)??Infinity)){dist.set(k,c);q.push([c+Math.abs(tx-x)+Math.abs(ty-y)+(t===torch?0:7),c,x,y,t,k]);}
 }
 relax(0,0,torch,0);
 while(q.a.length){const [,c,x,y,t,k]=q.pop();if(c!==dist.get(k))continue;
  if(x===tx&&y===ty&&t===torch){console.log(c);break;}
  relax(x,y,3-region(x,y)-t,c+7);
  for(const [xx,yy] of [[x+1,y],[x-1,y],[x,y+1],[x,y-1]])if(xx>=0&&yy>=0&&region(xx,yy)!==t)relax(xx,yy,t,c+1);
 }
}
