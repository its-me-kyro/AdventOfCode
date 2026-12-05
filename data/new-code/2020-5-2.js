const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const a=text.split(/\r?\n/).map(s=>parseInt(s.replace(/[FL]/g,'0').replace(/[BR]/g,'1'),2)).sort((a,b)=>a-b);if(PART===1)console.log(a.at(-1));else{const i=a.findIndex((x,i)=>i>0&&x-a[i-1]===2);if(i<0)throw Error('no seat');console.log(a[i]-1);}
