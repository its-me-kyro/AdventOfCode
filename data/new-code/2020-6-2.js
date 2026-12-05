const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
let ans=0;for(const b of text.split(/\r?\n\s*\r?\n/)){const a=b.split(/\s+/).map(s=>new Set(s));for(const c of 'abcdefghijklmnopqrstuvwxyz')ans+=PART===1?a.some(s=>s.has(c)):a.every(s=>s.has(c));}console.log(ans);
