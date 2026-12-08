// 2026 Day 8 Part 2: Word Pass
// Original story: https://adventofcode.com/2026/day/8
// Problem: Extract the password after adding 100 trillion to the starting position.
// Approach: Use the same backward index lookup with integer arithmetic; never construct the full string.
// Provenance: Project contribution; see contribution credit
// Contribution credit: @its-me-kyro
// Version: 26.9

"use strict";
const fs = require("node:fs");
const SHIFT = 100000000000000n;

function triangular(n) {
    return n * (n + 1n) / 2n;
}

function password(seed, start, length) {
    if (!seed.length || start < 1n || length < 0n) {
        throw new Error("Expected a nonempty seed, positive start, and nonnegative length");
    }
    const size = BigInt(seed.length);
    function letterAt(index) {
        while (index >= size) {
            const extra = index - size;
            // Find the first step n whose end T(n) is past extra.
            let lo = 0n, hi = 1n;
            while (triangular(hi) <= extra) hi *= 2n;
            while (lo + 1n < hi) {
                const mid = (lo + hi) / 2n;
                if (triangular(mid) <= extra) lo = mid;
                else hi = mid;
            }
            const offset = extra - triangular(lo);
            index = 2n * lo - offset;
        }
        return seed[Number(index)];
    }
    const output = [];
    for (let i = 0n; i < length; i++) output.push(letterAt(start - 1n + i));
    return output.join("");
}

function solve(text) {
    const fields = new Map();
    for (const line of text.split(/\r?\n/)) {
        if (!line.trim()) continue;
        const colon = line.indexOf(":");
        if (colon < 0) throw new Error("Expected a field followed by a colon");
        fields.set(line.slice(0, colon).trim(), line.slice(colon + 1).trim());
    }
    return password(fields.get("Seed"), BigInt(fields.get("Password start")) + SHIFT,
                    BigInt(fields.get("Password length")));
}

if (require.main === module) {
    console.log(solve(fs.readFileSync(process.argv[2] ?? "input.txt", "utf8")));
}
