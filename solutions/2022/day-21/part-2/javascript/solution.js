// 2022 Day 21 Part 2: Monkey Math
// Original story: https://adventofcode.com/2022/day/21
// Problem: Solve humn so root children are equal.
// Approach: Use symbolic linear/rational equations or invert operations along unique unknown path, verify equality.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART=2;
const fs=require('node:fs'),n=new Map();
for(const row of fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/)){
 const [k,v]=row.split(': '),t=v.split(/\s+/);n.set(k,t.length===1?BigInt(v):t);
}
function div(a,b){if(!b||a%b)throw Error('division is not exact');return a/b;}
function op(o,a,b){switch(o){case '+':return a+b;case '-':return a-b;case '*':return a*b;case '/':return div(a,b);default:throw Error('unknown operator');}}
let h=null;
const memo=new Map(),deps=new Map();
function val(k){if(k==='humn'&&h!==null)return h;if(memo.has(k))return memo.get(k);
 const x=n.get(k),v=typeof x==='bigint'?x:op(x[1],val(x[0]),val(x[2]));memo.set(k,v);return v;}
function dep(k){if(k==='humn')return true;if(deps.has(k))return deps.get(k);
 const x=n.get(k),d=typeof x!=='bigint'&&(dep(x[0])||dep(x[2]));deps.set(k,d);return d;}
function isolate(k,t){while(k!=='humn'){
 const [a,o,b]=n.get(k),left=dep(a);if(left===dep(b))throw Error('expected exactly one dependent operand');
 const c=val(left?b:a);switch(o){case '+':t-=c;break;case '-':t=left?t+c:c-t;break;case '*':t=div(t,c);break;
 case '/':if(left&&!c)throw Error('zero divisor');t=left?t*c:div(c,t);break;default:throw Error('unknown operator');}
 k=left?a:b;
}return t;}
if(PART===1)console.log(val('root').toString());else{
 const [a,_,b]=n.get('root');if(dep(a)===dep(b))throw Error('expected exactly one dependent root operand');
 h=dep(a)?isolate(a,val(b)):isolate(b,val(a));memo.clear();
 if(val(a)!==val(b))throw Error('candidate does not satisfy root equality');console.log(h.toString());
}
