// 2016 Day 21 Part 2: Scrambled Letters and Hash
// Original story: https://adventofcode.com/2016/day/21
// Problem: Recover original password from scrambled result.
// Approach: Reverse instructions; invert each operation, enumerate rotations for position-based rotate.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("node:fs");
const args = process.argv.slice(2);
if (args.length && (args.length !== 2 || args[0] !== "--target")) throw Error("Expected --target VALUE");
let start = args.length ? args[1] : "fbgdceah";
if (!/^[a-z]+$/.test(start) || new Set(start).size !== start.length) throw Error("Expected distinct lowercase letters");
const patterns = [
    ["swap", /^swap position (\d+) with position (\d+)$/],
    ["letter", /^swap letter ([a-z]) with letter ([a-z])$/],
    ["rotate", /^rotate (left|right) (\d+) steps?$/],
    ["based", /^rotate based on position of letter ([a-z])$/],
    ["reverse", /^reverse positions (\d+) through (\d+)$/],
    ["move", /^move position (\d+) to position (\d+)$/],
];
function parse(line) {
    for (const [op, regex] of patterns) {
        const m = regex.exec(line);
        if (m) return [op, ...m.slice(1)];
    }
    throw Error("Unknown operation: " + line);
}
function rotate(s, steps) {
    steps = ((steps % s.length) + s.length) % s.length;
    return s.slice(s.length - steps) + s.slice(0, s.length - steps);
}
function apply(s, [op, x, y], reverse = false) {
    if (op === "based") {
        const i = s.indexOf(x);
        if (i < 0) throw Error("Letter absent from string");
        return rotate(s, 1 + i + Number(i >= 4));
    }
    if (op === "rotate") {
        const steps = Number(BigInt(y) % BigInt(s.length));
        return rotate(s, steps * ((x === "right") !== reverse ? 1 : -1));
    }
    let a = op === "letter" ? s.indexOf(x) : Number(x);
    let b = op === "letter" ? s.indexOf(y) : Number(y);
    if (a < 0 || a >= s.length || b < 0 || b >= s.length) throw Error("Position outside string");
    const t = [...s];
    if (op === "swap" || op === "letter") [t[a], t[b]] = [t[b], t[a]];
    else if (op === "reverse") {
        if (a > b) throw Error("Reversed interval");
        t.splice(a, b - a + 1, ...t.slice(a, b + 1).reverse());
    } else if (op === "move") {
        if (reverse) [a, b] = [b, a];
        t.splice(b, 0, t.splice(a, 1)[0]);
    }
    return t.join("");
}
const ops = fs.readFileSync("input.txt", "utf8").split(/\r?\n/).map(s => s.trim()).filter(Boolean).map(parse);
if (2 === 1) {
    for (const op of ops) start = apply(start, op);
    console.log(start);
} else {
    let candidates = new Set([start]);
    for (const op of ops.reverse()) {
        const parents = new Set();
        for (const s of candidates) {
            if (op[0] === "based") for (let k = 0; k < s.length; k++) {
                const t = rotate(s, k);
                if (apply(t, op) === s) parents.add(t);
            } else parents.add(apply(s, op, true));
        }
        candidates = parents;
    }
    if (candidates.size !== 1) throw Error("Expected one preimage, found " + candidates.size);
    console.log([...candidates][0]);
}
