// 2024 Day 25 Part 1: Code Chronicle
// Original story: https://adventofcode.com/2024/day/25
// Problem: Count compatible lock/key profiles.
// Approach: Convert schematics to column heights and count pairs whose sums fit interior height.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require('node:fs');
function solve(raw) {
    const clean = raw.trim();
    if (!clean) return 0;
    const locks = [], keys = [];
    let h, w;
    for (const block of clean.split(/\r?\n[ \t]*\r?\n(?:[ \t]*\r?\n)*/)) {
        const rows = block.split(/\r?\n/).map(x => x.trim());
        const height = rows.length, width = rows[0].length;
        if (height < 3 || !width || rows.some(x => x.length !== width || /[^.#]/.test(x))) throw Error('invalid schematic');
        if (h !== undefined && (height !== h || width !== w)) throw Error('schematic sizes must match');
        [h, w] = [height, width];
        const isLock = rows[0] === '#'.repeat(w) && rows[h-1] === '.'.repeat(w);
        const isKey = rows[0] === '.'.repeat(w) && rows[h-1] === '#'.repeat(w);
        if (!isLock && !isKey) throw Error('expected filled and empty edges');
        const pins = Array(w).fill(-1);
        for (let x = 0; x < w; x++) {
            let open = false;
            for (let y = 0; y < h; y++) {
                const c = rows[isLock ? y : h - 1 - y][x];
                if (c === '.') open = true;
                else {
                    if (open) throw Error('schematic pin is not contiguous');
                    pins[x]++;
                }
            }
        }
        (isLock ? locks : keys).push(pins);
    }
    let result = 0n;
    for (const l of locks) for (const k of keys) if (l.every((v,i) => v+k[i] <= h-2)) result++;
    return result;
}
console.log(solve(fs.readFileSync('input.txt','utf8')).toString());
