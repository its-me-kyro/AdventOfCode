import { readFileSync } from 'node:fs';
const seen = new Set<number>();
for (const n of readFileSync('input.txt','utf8').trim().split(/\s+/).map(Number)) {
  if (seen.has(2020-n)) { console.log(n*(2020-n)); break; }
  seen.add(n);
}
