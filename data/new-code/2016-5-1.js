const fs=require("node:fs");
const crypto=require("node:crypto");
const door=fs.readFileSync("input.txt","utf8").trim(), digits="0123456789abcdef";
const answer=1===1?[]:Array(8).fill("");
let filled=0;
for(let i=0;filled<8;++i) {
    const d=crypto.createHash("md5").update(door+i).digest();
    if(d[0]||d[1]||d[2]>=16)continue;
    const position=d[2];
    if(1===1)answer.push(digits[position]);
    else {
        if(position>=8||answer[position])continue;
        answer[position]=digits[d[3]>>4];
    }
    ++filled;
}
console.log(answer.join(""));
