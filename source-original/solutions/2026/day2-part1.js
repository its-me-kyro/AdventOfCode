const fs = require("fs");

const input = fs.readFileSync("input.txt", "utf8").trim();

const colors = "roygbv";

// Part 1: Follow the original program.
function part1(program) {
    let position = 0;
    let distance = 0;

    for (const color of program) {
        const next = colors.indexOf(color);
        const steps = (next - position + 6) % 6 || 6;

        distance += steps;
        position = next;
    }

    return distance;
}

// Part 2: Find the maximum distance by rearranging the program.
function part2(program) {
    const counts = Array(6).fill(0);

    for (const color of program) {
        counts[colors.indexOf(color)]++;
    }

    let position = 0;
    let distance = 0;

    while (counts.some(count => count > 0)) {
        let best = -1;
        let bestDistance = -1;

        for (let i = 0; i < 6; i++) {
            if (counts[i] === 0) continue;

            const steps = (i - position + 6) % 6 || 6;

            if (steps > bestDistance) {
                bestDistance = steps;
                best = i;
            }
        }

        distance += bestDistance * counts[best];
        counts[best] = 0;
        position = best;
    }

    return distance;
}

console.log("Part 1:", part1(input));
console.log("Part 2:", part2(input));