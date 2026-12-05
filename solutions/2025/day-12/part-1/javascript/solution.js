// 2025 Day 12 Part 1: Christmas Tree Farm
// Original story: https://adventofcode.com/2025/day/12
// Problem: Count regions that can pack requested quantities of polyomino presents.
// Approach: Generate rotations/reflections and legal placements, solve nonoverlap packing by backtracking; use area bounds and sufficient block packing where valid.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("fs");
const PART = 1;
const text = fs.readFileSync("input.txt", "utf8").replace(/\r/g, "");
const shapes=new Map(),regions=[];let key;for(const line of text.split('\n')){if(/^\d+:$/.test(line)){key=Number(line.slice(0,-1));shapes.set(key,[]);}else if(/^\d+x\d+:/.test(line)){let [a,b]=line.split(':'),[w,h]=a.split('x').map(Number);regions.push([w,h,b.trim().split(/\s+/).map(Number)]);}else if(line.trim())shapes.get(key).push(line.trim());}
function orientations(rows){let p=[];rows.forEach((r,y)=>[...r].forEach((c,x)=>{if(c==='#')p.push([x,y]);}));let out=new Map();for(let turn=0;turn<4;turn++){for(const f of [1,-1]){let q=p.map(([x,y])=>[x*f,y]),a=Math.min(...q.map(v=>v[0])),b=Math.min(...q.map(v=>v[1]));q=q.map(([x,y])=>[x-a,y-b]).sort((a,b)=>a[0]-b[0]||a[1]-b[1]);out.set(JSON.stringify(q),q);}p=p.map(([x,y])=>[-y,x]);}return [...out.values()];}const orient=new Map([...shapes].map(([i,r])=>[i,orientations(r)]));
function fits(w,h,counts){let total=counts.reduce((a,b)=>a+b,0);if(!total)return true;let area=0,bw=1,bh=1;for(let i=0;i<counts.length;i++)if(counts[i]){let v=orient.get(i);area+=v[0].length*counts[i];for(const o of v)for(const [x,y] of o){bw=Math.max(bw,x+1);bh=Math.max(bh,y+1);}}if(area>w*h)return false;if(Math.floor(w/bw)*Math.floor(h/bh)>=total)return true;let options=new Map();for(let i=0;i<counts.length;i++)if(counts[i]){let masks=new Set();for(const o of orient.get(i)){let mx=Math.max(...o.map(v=>v[0])),my=Math.max(...o.map(v=>v[1]));for(let y=0;y<h-my;y++)for(let x=0;x<w-mx;x++){let m=0n;for(const [a,b] of o)m|=1n<<BigInt((y+b)*w+x+a);masks.add(m);}}if(masks.size<counts[i])return false;options.set(i,[...masks]);}let types=[...options.keys()].sort((a,b)=>options.get(a).length-options.get(b).length);function search(k,left,start,used){if(k===types.length)return true;if(!left)return search(k+1,counts[types[k+1]]||0,0,used);let masks=options.get(types[k]);for(let j=start;j<=masks.length-left;j++)if(!(used&masks[j])&&search(k,left-1,j+1,used|masks[j]))return true;return false;}return search(0,counts[types[0]],0,0n);}
console.log(regions.filter(([w,h,c])=>fits(w,h,c)).length);
