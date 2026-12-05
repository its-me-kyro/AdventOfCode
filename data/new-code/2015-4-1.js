// Local Advent of Code hash-prefix puzzle.
const {readFileSync} = require('node:fs');
const {createHash} = require('node:crypto');
const key = readFileSync('input.txt', 'utf8').trim();
const prefix = '0'.repeat(1 + 4);
for (let i = 1; ; i++) {
    if (createHash('md5').update(key + i).digest('hex').startsWith(prefix)) {
        console.log(i);
        break;
    }
}
