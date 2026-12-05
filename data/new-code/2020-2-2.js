const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
let ans=0;for(const l of text.split(/\r?\n/)){const [,a,b,c,s]=l.match(/^(\d+)-(\d+) (.): (.*)$/);const x=Number(a),y=Number(b);if(PART===1){const n=[...s].filter(t=>t===c).length;ans+=n>=x&&n<=y;}else ans+=(s[x-1]===c)!==(s[y-1]===c);}console.log(ans);
