// 2026 Day 7 Part 2: Lava Flows
// Original story: https://adventofcode.com/2026/day/7
// Problem: Find the coordinates of the location literally named X, even when multiple clues name the same location.
// Approach: Order X last and eliminate other variables using exact integer row operations. Read X from its pivot row.
// Provenance: Project contribution; see contribution credit
// Contribution credit: @its-me-kyro
// Version: 26.8

"use strict";

const fs = require("node:fs");
const TARGET = "X";

function gcd(a, b) {
    while (b !== 0n) [a, b] = [b, a % b];
    return a < 0n ? -a : a;
}

function parse(text) {
    const raw = [];
    for (const line of text.split(/\r?\n/).map(s => s.trim()).filter(Boolean)) {
        const row = new Map();
        const add = (key, n) => {
            const value = (row.get(key) ?? 0n) + n;
            if (value) row.set(key, value);
            else row.delete(key);
        };
        let x = 0n, y = 0n, m;
        if ((m = line.match(/^([A-Z]+) is at ([+-]?\d+),([+-]?\d+)$/))) {
            add(m[1], 1n);
            x = BigInt(m[2]); y = BigInt(m[3]);
        } else if ((m = line.match(/^([A-Z]+) is ([+-]?\d+),([+-]?\d+) from ([A-Z]+)$/))) {
            add(m[1], 1n); add(m[4], -1n);
            x = BigInt(m[2]); y = BigInt(m[3]);
        } else if ((m = line.match(/^([A-Z]+) is between ([A-Z]+) and ([A-Z]+)$/))) {
            add(m[1], 2n); add(m[2], -1n); add(m[3], -1n);
        } else throw new Error(`Unrecognized instruction: ${line}`);
        raw.push([row, x, y]);
    }
    return raw;
}

function solve(text) {
    const raw = parse(text);
    const uses = new Map();
    raw.forEach(([row], i) => {
        for (const key of row.keys()) {
            if (!uses.has(key)) uses.set(key, []);
            uses.get(key).push(i);
        }
    });
    // Only equations in the target's connected component can constrain it.
    const names = new Set([TARGET]), chosen = new Set();
    for (const name of names) {
        for (const i of uses.get(name) ?? []) {
            if (!chosen.has(i)) {
                chosen.add(i);
                for (const other of raw[i][0].keys()) names.add(other);
            }
        }
    }
    const sorted = [...names].filter(name => name !== TARGET).sort(
        (a, b) => uses.get(a).length - uses.get(b).length || a.localeCompare(b));
    const ids = new Map([...sorted, TARGET].map((v, i) => [v, i]));
    const target = ids.get(TARGET);
    const pivots = new Map();
    for (const i of [...chosen].sort((a, b) => raw[a][0].size - raw[b][0].size || a - b)) {
        let [terms, x, y] = raw[i];
        const row = new Map([...terms].map(([v, c]) => [ids.get(v), c]));
        let stored = false;
        while (row.size) {
            let col = target;
            for (const v of row.keys()) col = Math.min(col, v);
            if (!pivots.has(col)) {
                pivots.set(col, [row, x, y]);
                stored = true;
                break;
            }
            const [base, bx, by] = pivots.get(col);
            // Cross-multiply and divide by a common factor; no rounding.
            let a = base.get(col), b = row.get(col), g = gcd(a, b);
            a /= g; b /= g;
            for (const [v, c] of row) row.set(v, a * c);
            for (const [v, c] of base) {
                const value = (row.get(v) ?? 0n) - b * c;
                if (value) row.set(v, value);
                else row.delete(v);
            }
            x = a * x - b * bx;
            y = a * y - b * by;
            g = gcd(x, y);
            for (const c of row.values()) {
                if (g === 1n) break;
                g = gcd(g, c);
            }
            if (g > 1n) {
                for (const [v, c] of row) row.set(v, c / g);
                x /= g; y /= g;
            }
        }
        if (!stored && (x || y)) throw new Error("Inconsistent location instructions");
    }
    if (!pivots.has(target)) throw new Error(`No unique position for ${TARGET}`);
    const [row, x, y] = pivots.get(target), d = row.get(target);
    if (x % d || y % d) throw new Error("Expected integral target coordinates");
    return `${x / d},${y / d}`;
}

if (require.main === module) {
    console.log(solve(fs.readFileSync(process.argv[2] ?? "input.txt", "utf8")));
}
