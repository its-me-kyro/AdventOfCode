// 2020 Day 19 Part 2: Monster Messages
// Original story: https://adventofcode.com/2020/day/19
// Problem: Use recursive rules 8 and 11.
// Approach: Use bounded-by-message-length chart parsing or recursive matching with progress.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const [rs,ms]=text.split(/\r?\n\s*\r?\n/),rules=new Map();for(const l of rs.split(/\r?\n/)){const [n,r]=l.split(': ');rules.set(+n,r.includes('"')?r.replaceAll('"',''):r.split(' | ').map(s=>s.split(' ').map(Number)));}if(PART===2&&rules.has(8)&&rules.has(11)){rules.set(8,[[42],[42,8]]);rules.set(11,[[42,31],[42,11,31]]);}function valid(s){const memo=new Map();function ends(r,i){if(i>=s.length)return new Set();const k=`${r},${i}`;if(memo.has(k))return memo.get(k);const rule=rules.get(r),out=new Set();if(typeof rule==='string'){if(s[i]===rule)out.add(i+1);}else for(const seq of rule){let positions=new Set([i]);for(const n of seq)positions=new Set([...positions].flatMap(p=>[...ends(n,p)]));for(const p of positions)out.add(p);}memo.set(k,out);return out;}return ends(0,0).has(s.length);}console.log(ms.split(/\r?\n/).filter(valid).length);
