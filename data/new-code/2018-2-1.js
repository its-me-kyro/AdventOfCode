const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const ids=text.split(/\r?\n/);if(PART===1){let two=0,three=0;for(const id of ids){const m=new Map();for(const c of id)m.set(c,(m.get(c)||0)+1);const a=[...m.values()];two+=a.includes(2);three+=a.includes(3);}console.log(two*three);}else{outer:for(let i=0;i<ids.length;i++)for(let j=i+1;j<ids.length;j++){const a=ids[i],b=ids[j];if(a.length!==b.length)continue;const common=[...a].filter((c,k)=>c===b[k]).join('');if(common.length===a.length-1){console.log(common);break outer;}}}
