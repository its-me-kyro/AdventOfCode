const fs=require('node:fs'), digits='=-012', cols=[];
for(const row of fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/)){
 [...row.trim()].reverse().forEach((c,i)=>{const n=digits.indexOf(c);if(n<0)throw Error('invalid digit');cols[i]=(cols[i]||0n)+BigInt(n-2);});
}
let out=[],carry=0n;
function collect(v){const r=((v+2n)%5n+5n)%5n-2n;out.push(digits[Number(r+2n)]);carry=(v-r)/5n;}
for(const x of cols)collect(x+carry);while(carry)collect(carry);
console.log(out.reverse().join('').replace(/^0+/,'')||'0');
