const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const a=text.split(/\r?\n/),score=c=>c>='a'?c.charCodeAt(0)-96:c.charCodeAt(0)-38;let ans=0;if(PART===1){for(const s of a){const n=s.length/2;ans+=score([...s.slice(0,n)].find(c=>s.slice(n).includes(c)));}}else for(let i=0;i<a.length;i+=3)ans+=score([...a[i]].find(c=>a[i+1].includes(c)&&a[i+2].includes(c)));console.log(ans);
