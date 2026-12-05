const fs = require('node:fs');
const colors = 'roygbv';
let pos = 0, distance = 0;
for (const color of fs.readFileSync('input.txt','utf8').trim()) {
  const next = colors.indexOf(color);
  if (next < 0) throw new Error(`Unknown color ${color}`);
  distance += (next - pos + 6) % 6 || 6;
  pos = next;
}
console.log(distance);
