const fs = require("fs");

const input = fs.readFileSync("./input.txt", "utf8").trim();

function minInstructions(barcode) {
    const n = barcode.length;

    for (let len = 1; len <= n; len++) {
        const pattern = Array(len).fill(null);
        let valid = true;

        for (let i = 0; i < n; i++) {
            const color = barcode[i];

            if (color === "?") continue;

            const pos = i % len;

            if (pattern[pos] === null) {
                pattern[pos] = color;
            } else if (pattern[pos] !== color) {
                valid = false;
                break;
            }
        }

        if (valid) return len;
    }

    return n;
}

const barcodes = input.split(/\r?\n/).filter(Boolean);

const results = barcodes.map(minInstructions);
const total = results.reduce((sum, value) => sum + value, 0);

console.log("Individual instruction counts:", results);
console.log("Total instructions:", total);