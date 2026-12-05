// 2020 Day 9 Part 1: Encoding Error
// Original story: https://adventofcode.com/2020/day/9
// Problem: Find first value not sum of two distinct previous 25 entries.
// Approach: Maintain window and test two-sum with multiplicities.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const a=text.split(/\s+/).map(BigInt),args=process.argv.slice(2),k=args.includes('--preamble')?Number(args[args.indexOf('--preamble')+1]):25;let target;for(let i=k;i<a.length;i++){const seen=new Set();let ok=false;for(const x of a.slice(i-k,i)){if(seen.has(a[i]-x)){ok=true;break;}seen.add(x);}if(!ok){target=a[i];break;}}if(target===undefined)throw Error('no invalid number');if(PART===1)console.log(target.toString());else{const seen=new Map([[0n,0]]);let s=0n;for(let i=1;i<=a.length;i++){s+=a[i-1];const j=seen.get(s-target);if(j!==undefined&&i-j>=2){const b=a.slice(j,i).sort((x,y)=>x<y?-1:x>y?1:0);console.log((b[0]+b.at(-1)).toString());break;}if(!seen.has(s))seen.set(s,i);}}
