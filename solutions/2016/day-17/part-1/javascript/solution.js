// 2016 Day 17 Part 1: Two Steps Forward
// Original story: https://adventofcode.com/2016/day/17
// Problem: Find shortest route through vault doors controlled by MD5 of passcode plus path.
// Approach: BFS on position and complete path; door state depends on path, not only coordinates.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require("node:fs");
const crypto=require("node:crypto");
const key=fs.readFileSync("input.txt","utf8").trim(), directions=[[0,-1,"U"],[0,1,"D"],[-1,0,"L"],[1,0,"R"]];
const states=[[0,0,""]];
let head=0, longest=-1;
while(head<states.length) {
    const [x,y,path]=states[head++];
    if(x===3 && y===3) {
        if(1===1) {console.log(path);process.exit(0);}
        longest=Math.max(longest,path.length); continue;
    }
    const doors=crypto.createHash("md5").update(key+path).digest("hex");
    for(let i=0; i<4;++i){
        const [dx,dy,move]=directions[i], nx=x+dx, ny=y+dy;
        if("bcdef".includes(doors[i]) && nx>=0 && nx<4 && ny>=0 && ny<4)states.push([nx,ny,path+move]);
    }
}
console.log(longest<0?"no path":String(longest));
