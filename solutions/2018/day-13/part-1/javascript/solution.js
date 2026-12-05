// 2018 Day 13 Part 1: Mine Cart Madness
// Original story: https://adventofcode.com/2018/day/13
// Problem: Find first cart collision.
// Approach: Simulate reading-order turns, track occupied positions and curve/intersection direction.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs'), PART=1;
const track=fs.readFileSync('input.txt','utf8').split(/\r?\n/).map(s=>[...s]);
const carts=[], dx=[0,1,0,-1], dy=[-1,0,1,0];
track.forEach((row,y)=>row.forEach((k,x)=>{
  const d='^>v<'.indexOf(k);
  if(d>=0){carts.push({x,y,d,t:0,alive:true}); row[x]=d%2?'-':'|';}
}));
const seen=new Set(), pos=(x,y)=>x+','+y;
while(true){
  const active=carts.filter(c=>c.alive).sort((a,b)=>a.y-b.y||a.x-b.x);
  if(!active.length || PART===2&&active.length===1){
    console.log(active.length?pos(active[0].x,active[0].y):'none'); break;
  }
  const key=active.map(({x,y,d,t})=>[x,y,d,t].join(',')).join(';');
  if(seen.has(key)){console.log('none');break;}
  seen.add(key);
  const at=new Map(active.map(c=>[pos(c.x,c.y),c]));
  for(const c of active){
    if(!c.alive) continue;
    at.delete(pos(c.x,c.y)); c.x+=dx[c.d]; c.y+=dy[c.d];
    const k=pos(c.x,c.y);
    if(at.has(k)){
      if(PART===1){console.log(k);process.exit(0);}
      at.get(k).alive=false;c.alive=false;at.delete(k);continue;
    }
    const tile=track[c.y]?.[c.x];
    if(!tile||!'-|/\\+'.includes(tile)) throw Error('cart left track');
    if(tile==='/') c.d^=1;
    else if(tile==='\\') c.d^=3;
    else if(tile==='+'){c.d=(c.d+c.t+3)%4;c.t=(c.t+1)%3;}
    at.set(k,c);
  }
}
