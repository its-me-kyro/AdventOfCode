// 2019 Day 16 Part 2: Flawed Frequency Transmission
// Original story: https://adventofcode.com/2019/day/16
// Problem: Decode at large repeated-signal offset.
// Approach: When offset lies in second half, use reverse cumulative sums modulo ten for each phase.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const part=2,base=Array.from(require('fs').readFileSync('input.txt','utf8').trim(),Number),a={};
for(let i=2;i<process.argv.length;i+=2)a[process.argv[i]]=Number(process.argv[i+1]);
const phases=a['--phases']??100;
function step(s){const n=s.length,p=new Int32Array(n+1),out=new Uint8Array(n);for(let j=0;j<n;j++)p[j+1]=p[j]+s[j];for(let k=1;k<=n;k++){let t=0,j=k-1;while(j<n){t+=p[Math.min(j+k,n)]-p[j];j+=2*k;if(j<n){t-=p[Math.min(j+k,n)]-p[j];j+=2*k;}}out[k-1]=Math.abs(t)%10;}return out;}
let s=base,o=0;
if(part===2){const n=base.length*(a['--repeat']??10000);o=a['--offset']??Number(base.slice(0,7).join(''));if(o<0||o>n-8)throw Error('message offset is out of range');if(o>=Math.floor(n/2)){s=Uint8Array.from({length:n-o},(_,i)=>base[(i+o)%base.length]);for(let k=0;k<phases;k++){let t=0;for(let j=s.length-1;j>=0;j--){t=(t+s[j])%10;s[j]=t;}}console.log(s.slice(0,8).join(''));process.exit(0);}s=Uint8Array.from({length:n},(_,i)=>base[i%base.length]);}
for(let k=0;k<phases;k++)s=step(s);
console.log(s.slice(o,o+8).join(''));
