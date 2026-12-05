const fs = require("fs");

const input = fs.readFileSync("input.txt", "utf8").trim();

const counts = new Map();

for (const line of input.split(/\s+/)) {
    const id = Number(line);
    counts.set(id, (counts.get(id) || 0) + 1);
}

const leastThree = [...counts.entries()]
    .sort((a, b) => a[1] - b[1])
    .slice(0, 3);

const answer = leastThree.reduce(
    (product, [id]) => product * id,
    1
);

console.log("Three least common IDs:", leastThree);
console.log("Part 2:", answer);