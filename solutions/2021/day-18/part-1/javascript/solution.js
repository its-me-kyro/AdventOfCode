// 2021 Day 18 Part 1: Snailfish
// Original story: https://adventofcode.com/2021/day/18
// Problem: Find magnitude of sum of nested pair numbers.
// Approach: Represent leaves with depth; add by increasing depth, repeatedly explode leftmost deep pair then split, reduce magnitude.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('fs');
const PART=1;
function flatten(n,d=0){
  if(Number.isSafeInteger(n)&&n>=0)return [[BigInt(n),d]];
  if(!Array.isArray(n)||n.length!==2)throw Error('Expected a nonnegative safe integer or pair');
  return [...flatten(n[0],d+1),...flatten(n[1],d+1)];
}

function add(a,b){
  const z=[...a,...b].map(([v,d])=>[v,d+1]);
  again: for(;;){
    for(let i=0;i+1<z.length;i++){
      const [v,d]=z[i], w=z[i+1][0];
      if(d>4&&d===z[i+1][1]){
        if(i)z[i-1][0]+=v;
        if(i+2<z.length)z[i+2][0]+=w;
        z.splice(i,2,[0n,d-1]);
        continue again;
      }
    }
    for(let i=0;i<z.length;i++){
      const [v,d]=z[i];
      if(v>=10n){
        z.splice(i,1,[v/2n,d+1],[(v+1n)/2n,d+1]);
        continue again;
      }
    }
    return z;
  }
}
function magnitude(a){
  const stack=[];
  for(let [v,d] of a){
    while(stack.length&&stack.at(-1)[1]===d){v=3n*stack.pop()[0]+2n*v;d--;}
    stack.push([v,d]);
  }
  if(stack.length!==1||stack[0][1]!==0)throw Error('Invalid pair tree');
  return stack[0][0];
}
const nums=fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/).filter(s=>s.trim()).map(s=>flatten(JSON.parse(s)));
if(PART===1)console.log(String(magnitude(nums.reduce(add))));
else{
  let best=null;
  for(let i=0;i<nums.length;i++)for(let j=0;j<nums.length;j++)if(i!==j){
    const x=magnitude(add(nums[i],nums[j]));
    if(best===null||x>best)best=x;
  }
  if(best===null)throw Error('Expected at least two numbers');
  console.log(String(best));
}
