// 2016 Day 14 Part 1: One-Time Pad
// Original story: https://adventofcode.com/2016/day/14
// Problem: Find index of 64th valid key.
// Approach: Cache MD5 strings; test first triplet against matching quintuple within next 1000 hashes.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require("node:fs");
const crypto=require("node:crypto");
const options={keys:64,lookahead:1000,rounds:1};
for(let i=2;i<process.argv.length;i+=2){
    const key=process.argv[i].slice(2),v=Number(process.argv[i+1]);
    if(!Object.hasOwn(options,key)||!Number.isSafeInteger(v)||v<1)throw new Error("Invalid search option");
    options[key]=v;
}
const salt=fs.readFileSync("input.txt","utf8").trim();

// The stretched variant hashes the lowercase hexadecimal encoding of the last
// digest. For a 32-byte message the MD5 length and pad words are constant.
// Convert each digest byte with a two-ASCII-character table, then compress one
// block. The compression schedule below is unrolled as specified by RFC 1321.
const lowerHex="0123456789abcdef";
const pair=Array.from({length:256},(_,i)=>lowerHex.charCodeAt(i>>4)|(lowerHex.charCodeAt(i&15)<<8));
const textWord=w=>pair[w&255]|(pair[(w>>>8)&255]<<16);
const rol=(x,n)=>(x<<n)|(x>>>(32-n));
function stretch(s) {
    const m0=textWord(s[0]),m1=textWord(s[0]>>>16),m2=textWord(s[1]),m3=textWord(s[1]>>>16),
          m4=textWord(s[2]),m5=textWord(s[2]>>>16),m6=textWord(s[3]),m7=textWord(s[3]>>>16);
    let a=0x67452301,b=0xefcdab89,c=0x98badcfe,d=0x10325476;
    a=(b+rol(a+((b&c)|(~b&d))+0xd76aa478+m0,7))|0;
    d=(a+rol(d+((a&b)|(~a&c))+0xe8c7b756+m1,12))|0;
    c=(d+rol(c+((d&a)|(~d&b))+0x242070db+m2,17))|0;
    b=(c+rol(b+((c&d)|(~c&a))+0xc1bdceee+m3,22))|0;
    a=(b+rol(a+((b&c)|(~b&d))+0xf57c0faf+m4,7))|0;
    d=(a+rol(d+((a&b)|(~a&c))+0x4787c62a+m5,12))|0;
    c=(d+rol(c+((d&a)|(~d&b))+0xa8304613+m6,17))|0;
    b=(c+rol(b+((c&d)|(~c&a))+0xfd469501+m7,22))|0;
    a=(b+rol(a+((b&c)|(~b&d))+0x698098d8+128,7))|0;
    d=(a+rol(d+((a&b)|(~a&c))+0x8b44f7af,12))|0;
    c=(d+rol(c+((d&a)|(~d&b))+0xffff5bb1,17))|0;
    b=(c+rol(b+((c&d)|(~c&a))+0x895cd7be,22))|0;
    a=(b+rol(a+((b&c)|(~b&d))+0x6b901122,7))|0;
    d=(a+rol(d+((a&b)|(~a&c))+0xfd987193,12))|0;
    c=(d+rol(c+((d&a)|(~d&b))+0xa679438e+256,17))|0;
    b=(c+rol(b+((c&d)|(~c&a))+0x49b40821,22))|0;
    a=(b+rol(a+((d&b)|(~d&c))+0xf61e2562+m1,5))|0;
    d=(a+rol(d+((c&a)|(~c&b))+0xc040b340+m6,9))|0;
    c=(d+rol(c+((b&d)|(~b&a))+0x265e5a51,14))|0;
    b=(c+rol(b+((a&c)|(~a&d))+0xe9b6c7aa+m0,20))|0;
    a=(b+rol(a+((d&b)|(~d&c))+0xd62f105d+m5,5))|0;
    d=(a+rol(d+((c&a)|(~c&b))+0x02441453,9))|0;
    c=(d+rol(c+((b&d)|(~b&a))+0xd8a1e681,14))|0;
    b=(c+rol(b+((a&c)|(~a&d))+0xe7d3fbc8+m4,20))|0;
    a=(b+rol(a+((d&b)|(~d&c))+0x21e1cde6,5))|0;
    d=(a+rol(d+((c&a)|(~c&b))+0xc33707d6+256,9))|0;
    c=(d+rol(c+((b&d)|(~b&a))+0xf4d50d87+m3,14))|0;
    b=(c+rol(b+((a&c)|(~a&d))+0x455a14ed+128,20))|0;
    a=(b+rol(a+((d&b)|(~d&c))+0xa9e3e905,5))|0;
    d=(a+rol(d+((c&a)|(~c&b))+0xfcefa3f8+m2,9))|0;
    c=(d+rol(c+((b&d)|(~b&a))+0x676f02d9+m7,14))|0;
    b=(c+rol(b+((a&c)|(~a&d))+0x8d2a4c8a,20))|0;
    a=(b+rol(a+(b^c^d)+0xfffa3942+m5,4))|0;
    d=(a+rol(d+(a^b^c)+0x8771f681+128,11))|0;
    c=(d+rol(c+(d^a^b)+0x6d9d6122,16))|0;
    b=(c+rol(b+(c^d^a)+0xfde5380c+256,23))|0;
    a=(b+rol(a+(b^c^d)+0xa4beea44+m1,4))|0;
    d=(a+rol(d+(a^b^c)+0x4bdecfa9+m4,11))|0;
    c=(d+rol(c+(d^a^b)+0xf6bb4b60+m7,16))|0;
    b=(c+rol(b+(c^d^a)+0xbebfbc70,23))|0;
    a=(b+rol(a+(b^c^d)+0x289b7ec6,4))|0;
    d=(a+rol(d+(a^b^c)+0xeaa127fa+m0,11))|0;
    c=(d+rol(c+(d^a^b)+0xd4ef3085+m3,16))|0;
    b=(c+rol(b+(c^d^a)+0x04881d05+m6,23))|0;
    a=(b+rol(a+(b^c^d)+0xd9d4d039,4))|0;
    d=(a+rol(d+(a^b^c)+0xe6db99e5,11))|0;
    c=(d+rol(c+(d^a^b)+0x1fa27cf8,16))|0;
    b=(c+rol(b+(c^d^a)+0xc4ac5665+m2,23))|0;
    a=(b+rol(a+(c^(b|~d))+0xf4292244+m0,6))|0;
    d=(a+rol(d+(b^(a|~c))+0x432aff97+m7,10))|0;
    c=(d+rol(c+(a^(d|~b))+0xab9423a7+256,15))|0;
    b=(c+rol(b+(d^(c|~a))+0xfc93a039+m5,21))|0;
    a=(b+rol(a+(c^(b|~d))+0x655b59c3,6))|0;
    d=(a+rol(d+(b^(a|~c))+0x8f0ccc92+m3,10))|0;
    c=(d+rol(c+(a^(d|~b))+0xffeff47d,15))|0;
    b=(c+rol(b+(d^(c|~a))+0x85845dd1+m1,21))|0;
    a=(b+rol(a+(c^(b|~d))+0x6fa87e4f+128,6))|0;
    d=(a+rol(d+(b^(a|~c))+0xfe2ce6e0,10))|0;
    c=(d+rol(c+(a^(d|~b))+0xa3014314+m6,15))|0;
    b=(c+rol(b+(d^(c|~a))+0x4e0811a1,21))|0;
    a=(b+rol(a+(c^(b|~d))+0xf7537e82+m4,6))|0;
    d=(a+rol(d+(b^(a|~c))+0xbd3af235,10))|0;
    c=(d+rol(c+(a^(d|~b))+0x2ad7d2bb+m2,15))|0;
    b=(c+rol(b+(d^(c|~a))+0xeb86d391,21))|0;
    s[0]=(0x67452301+a)|0; s[1]=(0xefcdab89+b)|0; s[2]=(0x98badcfe+c)|0; s[3]=(0x10325476+d)|0;
}

const words=[0,0,0,0];
function features(index) {
    const digest=crypto.createHash("md5").update(salt+index).digest();
    for (let k=0;k<4;++k)words[k]=digest.readInt32LE(k*4);
    for(let j=1;j<options.rounds;++j)stretch(words);
    let last=-1,n=0,triple=-1,mask=0;
    for(let j=0;j<32;++j) {
        const shift=((j>>1)%4)*8+(j%2===0?4:0);
        const digit=(words[j>>3]>>>shift)&15;
        if(digit===last)++n;else {last=digit;n=1;}
        if(n===3&&triple<0)triple=digit;
        if(n===5)mask|=(1<<digit);
    }
    return [triple,mask];
}
const width=options.lookahead+1,ring=Array.from({length:width},(_,i)=>features(i)),counts=Array(16).fill(0);
function adjust(m,delta) {for(let j=0;j<16&&m;++j,m>>>=1)if(m&1)counts[j]+=delta;}
for(let j=1;j<width;++j)adjust(ring[j][1],1);
for(let index=0,found=0;;++index) {
    const i=index%width,digit=ring[i][0];
    if(digit>=0&&counts[digit]>0&&++found===options.keys){console.log(index);break;}
    adjust(ring[(i+1)%width][1],-1);
    ring[i]=features(index+width);
    adjust(ring[i][1],1);
}
