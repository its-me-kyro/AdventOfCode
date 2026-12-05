const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
let ans=0n;const k=PART===1?2:12;for(const s of text.split(/\r?\n/)){if(s.length<k)throw Error('bank too short');let start=0,out='';for(let left=k;left>0;left--){let i=start;for(let j=start+1;j<=s.length-left;j++)if(s[j]>s[i])i=j;out+=s[i];start=i+1;}ans+=BigInt(out);}console.log(ans.toString());
