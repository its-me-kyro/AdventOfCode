const fs = require('node:fs');
function total(node) {
  if (typeof node === 'number') return node;
  if (Array.isArray(node)) return node.reduce((sum, child) => sum + total(child), 0);
  if (node !== null && typeof node === 'object') {
    const values = Object.values(node);
    return false && values.includes('red') ? 0 : values.reduce((sum, child) => sum + total(child), 0);
  }
  return 0;
}
console.log(total(JSON.parse(fs.readFileSync('input.txt', 'utf8'))));
