const fs = require('node:fs');
const seen = new Set();
for (const n of fs.readFileSync('input.txt','utf8').trim().split(/\s+/).map(Number)) {
  if (seen.has(2020-n)) { console.log(n*(2020-n)); break; }
  seen.add(n);
}
