const fs = require("fs");

const numbers = fs.readFileSync("input.txt", "utf8")
    .trim()
    .split(/\s+/)
    .map(Number);

const counts = new Map();

for (const n of numbers) {
    counts.set(n, (counts.get(n) || 0) + 1);
}

const topThree = [...counts.entries()]
    .sort((a, b) => b[1] - a[1])
    .slice(0, 3);

console.log("Top three IDs:", topThree);
console.log("Answer:", topThree.reduce((p, [id]) => p * id, 1));