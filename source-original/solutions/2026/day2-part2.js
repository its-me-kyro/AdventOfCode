const fs = require("fs");

const input = fs.readFileSync("input.txt", "utf8").trim();

const colors = "roygbv";
const counts = Array(6).fill(0);

// Count occurrences of each colour
for (const color of input) {
    const index = colors.indexOf(color);

    if (index === -1) {
        throw new Error(`Invalid color: ${color}`);
    }

    counts[index]++;
}

let position = 0; // Start at red
let distance = 0;

while (counts.some(count => count > 0)) {
    let best = -1;
    let maxDistance = -1;

    // Find the available colour with the greatest distance
    for (let i = 0; i < 6; i++) {
        if (counts[i] === 0) continue;

        const steps = (i - position + 6) % 6 || 6;

        if (steps > maxDistance) {
            maxDistance = steps;
            best = i;
        }
    }

    // First movement to this colour
    distance += maxDistance;

    // Remaining instructions of this colour each travel 6
    distance += (counts[best] - 1) * 6;

    // Update position and remove used instructions
    position = best;
    counts[best] = 0;
}

console.log("Part 2:", distance);