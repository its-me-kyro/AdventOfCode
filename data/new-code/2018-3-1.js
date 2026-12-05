const PART = 1;
const text = require("node:fs").readFileSync("input.txt", "utf8").trim();
const claims=text.split(/\r?\n/).map(l=>l.match(/\d+/g).map(Number)),m=new Map();for(const [id,x,y,w,h] of claims)for(let i=x;i<x+w;i++)for(let j=y;j<y+h;j++){const k=`${i},${j}`;m.set(k,(m.get(k)||0)+1);}if(PART===1)console.log([...m.values()].filter(v=>v>1).length);else{for(const [id,x,y,w,h] of claims){let ok=true;for(let i=x;i<x+w;i++)for(let j=y;j<y+h;j++)if(m.get(`${i},${j}`)!==1)ok=false;if(ok){console.log(id);break;}}}
