'use strict';
const text = require('node:fs').readFileSync('input.txt','utf8');
const match = text.match(/row\s+(\d+)\s*,?\s*column\s+(\d+)/i) ||
              text.match(/^\s*(\d+)[,\s]+(\d+)\s*$/);
if (!match) throw new Error('Expected row and column');
const row=BigInt(match[1]), col=BigInt(match[2]);
if (row<1n || col<1n) throw new Error('Coordinates are 1-based');
const d=row+col-2n, mod=33554393n;
let power=d*(d+1n)/2n+col-1n, base=252533n, result=20151125n;
while (power) {
    if (power&1n) result=result*base%mod;
    base=base*base%mod;
    power>>=1n;
}
console.log(result.toString());
