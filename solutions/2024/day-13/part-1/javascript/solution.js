// 2024 Day 13 Part 1: Claw Contraption
// Original story: https://adventofcode.com/2024/day/13
// Problem: Find minimum token costs for button equations with press limits.
// Approach: Solve 2x2 integer linear system; check nonnegative integer solutions and bounds, handle degenerate case.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const {readFileSync}=require('fs');
const part=1, cap=part===1?100n:null, offset=part===1?0n:10000000000000n;
const values=(readFileSync('input.txt','utf8').match(/[-+]?\d+/g)||[]).map(BigInt);
if(values.length%6||values.some(x=>x<0n))throw Error('Expected nonnegative machine coordinates');
function floor(a,b){const q=a/b;return a%b<0n?q-1n:q;}
function egcd(a,b){
    if(b===0n)return [a,1n,0n];
    const [g,x,y]=egcd(b,a%b);return [g,y,x-(a/b)*y];
}
function cost(a,b,c,d,x,y){
    const det=a*d-b*c;
    if(det!==0n){
        let n=x*d-y*c,m=a*y-b*x;
        if(n%det||m%det)return 0n;
        n/=det;m/=det;
        return n>=0n&&m>=0n&&(cap===null||(n<=cap&&m<=cap))?3n*n+m:0n;
    }
    if(a*y-b*x||c*y-d*x)return 0n;
    const [u,v,t]=a||c?[a,c,x]:[b,d,y];
    if(!(u||v))return 0n;
    if(!u||!v){const step=u||v,k=t/step; return t%step===0n&&(cap===null||k<=cap)?k*(u?3n:1n):0n;}
    const [g,i,j]=egcd(u,v); if(t%g)return 0n;
    const n=i*(t/g),m=j*(t/g),dn=v/g,dm=u/g;
    let lo=-floor(n,dn),hi=floor(m,dm);
    if(cap!==null){
        const p=-floor(cap-m,dm),q=floor(cap-n,dn);
        if(p>lo)lo=p;if(q<hi)hi=q;
    }
    if(lo>hi)return 0n;
    const k=3n*dn>=dm?lo:hi;
    return 3n*(n+dn*k)+m-dm*k;
}
let sum=0n;
for(let i=0;i<values.length;i+=6){
    const [a,b,c,d,x,y]=values.slice(i,i+6);
    sum+=cost(a,b,c,d,x+offset,y+offset);
}
console.log(sum.toString());
