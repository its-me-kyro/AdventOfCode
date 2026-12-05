const PART = 2;
const raw = require('fs').readFileSync('input.txt', 'utf8').trim();
const offsets = raw ? raw.split(/\s+/).map(Number) : [];
let pos = 0, steps = 0;
while (pos >= 0 && pos < offsets.length) {
  const offset = offsets[pos];
  offsets[pos] += PART === 2 && offset >= 3 ? -1 : 1;
  pos += offset;
  steps++;
}
console.log(steps);
