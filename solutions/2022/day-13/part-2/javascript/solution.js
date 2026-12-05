// 2022 Day 13 Part 2: Distress Signal
// Original story: https://adventofcode.com/2022/day/13
// Problem: Find product of divider packet indices after sorting.
// Approach: Sort all packets with same comparator and locate inserted dividers by identity.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs=require('fs'),part=2;
function parse(s){
    let i=0;
    const ws=()=>{while(i<s.length && /\s/.test(s[i])) i++;};
    function node(){
        ws();
        if(s[i]==='['){
            const a=[];i++;ws();
            if(s[i]===']'){i++;return a;}
            while(true){a.push(node());ws();const c=s[i++];if(c===']')return a;if(c!==',')throw Error('missing comma');}
        }
        const m=/^-?\d+/.exec(s.slice(i));if(!m)throw Error('invalid number');
        i+=m[0].length;return BigInt(m[0]);
    }
    const v=node();ws();if(i!==s.length)throw Error('trailing packet data');return v;
}
function cmp(a,b){
    if(typeof a==='bigint'&&typeof b==='bigint') return a>b?1:a<b?-1:0;
    if(typeof a==='bigint')a=[a];
    if(typeof b==='bigint')b=[b];
    for(let i=0;i<Math.min(a.length,b.length);i++){const n=cmp(a[i],b[i]);if(n)return n;}
    return Math.sign(a.length-b.length);
}
const p=fs.readFileSync('input.txt','utf8').split(/\r?\n/).filter(x=>x.trim()).map(parse);
if(part===1){
    if(p.length%2)throw Error('missing paired packet');
    let ans=0;for(let i=0;i<p.length;i+=2) if(cmp(p[i],p[i+1])<0)ans+=i/2+1;
    console.log(ans);
}else{
    const a=[[2n]],b=[[6n]];p.push(a,b);p.sort(cmp);
    console.log((p.indexOf(a)+1)*(p.indexOf(b)+1));
}
