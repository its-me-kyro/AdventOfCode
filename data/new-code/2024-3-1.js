const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
let on=true,ans=0;for(const m of text.matchAll(/mul\(([0-9]{1,3}),([0-9]{1,3})\)|do\(\)|don't\(\)/g)){if(m[0]==='do()')on=true;else if(m[0]==="don't()")on=false;else if(PART===1||on)ans+=Number(m[1])*Number(m[2]);}console.log(ans);
