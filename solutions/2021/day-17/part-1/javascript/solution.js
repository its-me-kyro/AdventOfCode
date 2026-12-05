// 2021 Day 17 Part 1: Trick Shot
// Original story: https://adventofcode.com/2021/day/17
// Problem: Find maximum height of trajectory hitting target.
// Approach: Enumerate bounded velocities or use triangular height for negative target y.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('fs');
const PART=1;
const z=fs.readFileSync('input.txt','utf8').match(/-?\d+/g);
if(!z||z.length!==4)throw Error('Expected four target bounds');
const [a,b,c,d]=z.map(Number);
const xmin=Math.min(a,b),xmax=Math.max(a,b),ymin=Math.min(c,d),ymax=Math.max(c,d);
if(![a,b,c,d].every(n=>Number.isSafeInteger(n)&&Math.abs(n)<=1000000))throw Error('Target bound outside supported exact integer domain');
if(ymax>=0)throw Error('This solver requires the official below-origin target domain');
let hits=0,best=0;
for(let vx0=Math.min(0,xmin);vx0<=Math.max(0,xmax);vx0++)
for(let vy0=ymin;vy0< -ymin;vy0++){
  let x=0,y=0,vx=vx0,vy=vy0;
  for(;;){
    x+=vx;y+=vy;vx-=Math.sign(vx);vy--;
    if(x>=xmin&&x<=xmax&&y>=ymin&&y<=ymax){hits++;best=Math.max(best,vy0>0?vy0*(vy0+1)/2:0);break;}
    if((y<ymin&&vy<=0)||(x<xmin&&vx<=0)||(x>xmax&&vx>=0))break;
  }
}
console.log(PART===1?best:hits);
