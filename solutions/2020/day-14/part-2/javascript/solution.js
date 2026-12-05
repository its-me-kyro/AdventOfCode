// 2020 Day 14 Part 2: Docking Data
// Original story: https://adventofcode.com/2020/day/14
// Problem: Apply floating mask to addresses.
// Approach: Expand floating bits into addresses; overwrite values and sum final memory.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
let mask='',m=new Map();for(const l of text.split(/\r?\n/)){if(l.startsWith('mask')){mask=l.split(' = ')[1];continue;}let [,a,v]=l.match(/^mem\[(\d+)\] = (\d+)$/);a=BigInt(a);v=BigInt(v);if(PART===1){for(let i=0;i<mask.length;i++){const bit=1n<<BigInt(mask.length-1-i);if(mask[i]==='0')v&=~bit;else if(mask[i]==='1')v|=bit;}m.set(a,v);}else{const floating=[];for(let i=0;i<mask.length;i++){const bit=1n<<BigInt(mask.length-1-i);if(mask[i]==='1')a|=bit;else if(mask[i]==='X'){floating.push(bit);a&=~bit;}}function store(i,a){if(i===floating.length){m.set(a,v);return;}store(i+1,a);store(i+1,a|floating[i]);}store(0,a);}}console.log([...m.values()].reduce((a,b)=>a+b,0n).toString());
