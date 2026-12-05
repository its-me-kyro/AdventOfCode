const PART = 2;
const lines = require('fs').readFileSync('input.txt', 'utf8').split(/\r?\n/);
let valid = 0;
for (const line of lines) {
  const phrase = line.trim();
  if (!phrase) continue;
  const keys = phrase.split(/\s+/).map(w => PART === 1 ? w : [...w].sort().join(''));
  if (keys.length === new Set(keys).size) valid++;
}
console.log(valid);
