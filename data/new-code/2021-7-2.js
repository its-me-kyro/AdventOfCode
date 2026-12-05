const PART = 2;
const fs = require("node:fs");
const a = fs.readFileSync("input.txt","utf8").trim().split(",").map(BigInt);
a.sort((x,y)=>x<y?-1:x>y?1:0);
const abs = n=>n<0n?-n:n;
if (PART===1) {
    const mid=a[Math.floor(a.length/2)];
    console.log(a.reduce((n,v)=>n+abs(v-mid),0n).toString());
} else {
    const sum=a.reduce((n,v)=>n+v,0n), count=BigInt(a.length);
    const floor=sum/count-(sum%count<0n?1n:0n);
    const cost=p=>a.reduce((n,v)=>{const d=abs(v-p); return n+d*(d+1n)/2n;},0n);
    const x=cost(floor), y=cost(floor+1n);
    console.log((x<y?x:y).toString());
}
