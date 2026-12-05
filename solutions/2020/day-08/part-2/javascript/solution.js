// 2020 Day 8 Part 2: Handheld Halting
// Original story: https://adventofcode.com/2020/day/8
// Problem: Repair one jmp/nop to terminate.
// Approach: Try each swap or use reverse reachability to exit; simulate repaired program.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const a=text.split(/\r?\n/).map(l=>{const [op,n]=l.split(' ');return [op,Number(n)];});function run(swap=-1){let i=0,acc=0;const seen=new Set();while(i>=0&&i<a.length&&!seen.has(i)){seen.add(i);let [op,n]=a[i];if(i===swap)op=op==='jmp'?'nop':'jmp';if(op==='acc')acc+=n;i+=op==='jmp'?n:1;}return [i===a.length,acc];}if(PART===1)console.log(run()[1]);else for(let i=0;i<a.length;i++)if(a[i][0]!=='acc'){const [ok,acc]=run(i);if(ok){console.log(acc);break;}}
