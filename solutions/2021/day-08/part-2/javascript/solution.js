// 2021 Day 8 Part 2: Seven Segment Search
// Original story: https://adventofcode.com/2021/day/8
// Problem: Decode all outputs.
// Approach: Deduce patterns by set inclusion among lengths five/six and known digits, then translate.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const fs=require("node:fs");
function mask(s) {
    if (!/^[a-g]+$/.test(s) || new Set(s).size!==s.length) throw Error("Malformed segment token");
    return [...s].reduce((n,c)=>n|(1<<(c.charCodeAt(0)-97)),0);
}
const size = n => {let c=0; for (;n;n&=n-1) ++c; return c;};
const subset = (a,b)=>(a&b)===a;
const unique = values=>{if (values.length!==1) throw Error("Ambiguous or invalid digit patterns"); return values[0];};
const known = ["abcefg","cf","acdeg","acdfg","bcdf","abdfg","abdefg","acf","abcdefg","abcdfg"].map(mask);
let total=0;
for (const line of fs.readFileSync("input.txt","utf8").split(/\r?\n/)) {
    if (!line.trim()) continue;
    const sides=line.split("|");
    if (sides.length!==2) throw Error("Malformed display");
    const [left,right]=sides.map(s=>s.trim().split(/\s+/).map(mask));
    if (PART===1) {
        total += right.filter(p=>[2,3,4,7].includes(size(p))).length;
        continue;
    }
    if (left.length!==10 || new Set(left).size!==10 || right.length!==4 || right.some(p=>!left.includes(p)))
        throw Error("Expected ten distinct patterns and four known outputs");
    const d = Array(10), group=n=>left.filter(p=>size(p)===n);
    for (const [n,len] of [[1,2],[7,3],[4,4],[8,7]]) d[n]=unique(group(len));
    const six=group(6), five=group(5);
    d[9]=unique(six.filter(p=>subset(d[4],p)));
    d[0]=unique(six.filter(p=>p!==d[9]&&subset(d[1],p)));
    d[6]=unique(six.filter(p=>p!==d[0]&&p!==d[9]));
    d[3]=unique(five.filter(p=>subset(d[1],p)));
    d[5]=unique(five.filter(p=>p!==d[3]&&subset(p,d[6])));
    d[2]=unique(five.filter(p=>p!==d[3]&&p!==d[5]));
    function signature(patterns, bit) { return patterns.reduce((n,p,j)=>n|((p&(1<<bit)?1:0)<<j),0); }
    const bits = [0,1,2,3,4,5,6];
    const wiring=bits.map(i=>unique(bits.filter(j=>signature(d,i)===signature(known,j))));
    if (new Set(wiring).size!==7 || new Set(d).size!==10) throw Error("Wiring is not one-to-one");
    total+=right.reduce((n,p)=>10*n+d.indexOf(p),0);
}
console.log(total);
