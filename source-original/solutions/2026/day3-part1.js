const fs = require("fs");

const input = fs.readFileSync("input.txt", "utf8").trim();

const grid = input.split(/\r?\n/);

const treeSets = grid.map(row => {
    const trees = new Set();

    for (let col = 0; col < row.length; col++) {
        if (row[col] === "#") {
            trees.add(col);
        }
    }

    return trees;
});

let squares = 0;

for (let top = 0; top < grid.length; top++) {
    for (let bottom = top + 1; bottom < grid.length; bottom++) {

        const side = bottom - top;

        const topTrees = treeSets[top];
        const bottomTrees = treeSets[bottom];

        for (const left of topTrees) {
            const right = left + side;

            if (
                topTrees.has(right) &&
                bottomTrees.has(left) &&
                bottomTrees.has(right)
            ) {
                squares++;
            }
        }
    }
}

console.log("Part 1:", squares);