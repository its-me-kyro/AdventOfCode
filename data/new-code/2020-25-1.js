const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const [a,b]=text.split(/\s+/).map(BigInt),mod=20201227n;let x=1n,y=1n;for(let i=0;i<Number(mod);i++){if(x===a){console.log(y.toString());break;}x=x*7n%mod;y=y*b%mod;}
