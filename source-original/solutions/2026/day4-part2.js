const fs = require("fs");

const input = fs.readFileSync("./input.txt", "utf8");
const barcode = input.replace(/\s/g, "");

const colors = ["r", "o", "y", "g", "b", "v"];

const n = barcode.length;

if (n === 0) {
    console.log("Total instructions: 0");
    process.exit(0);
}

// Build a bitset for each color.
const masks = Object.fromEntries(colors.map(c => [c, 0n]));

let knownMask = 0n;

for (const char of barcode) {
    for (const color of colors) {
        const bit = char === color ? 1n : 0n;

        masks[color] = (masks[color] << 1n) | BigInt(bit);
    }

    knownMask = (knownMask << 1n) | BigInt(
        char === "?" ? 0 : 1
    );
}

// Find the shortest compatible repeating sequence.
function minInstructions() {
    for (let len = 1; len <= n; len++) {
        const shift = BigInt(len);
        let valid = true;

        for (const color of colors) {
            const otherColors = knownMask ^ masks[color];

            if (((masks[color] >> shift) & otherColors) !== 0n) {
                valid = false;
                break;
            }
        }

        if (valid) return len;
    }

    return n;
}

const answer = minInstructions();

console.log("Barcode length:", n);
console.log("Minimum instructions:", answer);