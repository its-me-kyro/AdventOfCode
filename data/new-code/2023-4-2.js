const text=require("node:fs").readFileSync("input.txt","utf8");
const PART=2;
const ms=text.trim().split(/\r?\n/).filter(s=>s.trim()).map(line=>{
 const [a,b]=line.split(':')[1].split('|').map(s=>new Set(s.trim().split(/\s+/).filter(Boolean).map(Number)));
 return [...b].filter(k=>a.has(k)).length;
});
if(PART===1) console.log(ms.reduce((acc,m)=>acc+(m?1n<<BigInt(m-1):0n),0n).toString());
else {
 const copies=ms.map(()=>1n);
 ms.forEach((m,i)=>{for(let j=i+1;j<copies.length&&j<=i+m;j++)copies[j]+=copies[i];});
 console.log(copies.reduce((a,b)=>a+b,0n).toString());
}
