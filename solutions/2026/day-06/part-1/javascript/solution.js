// 2026 Day 6 Part 1: Obscured Airfield
// Original story: https://adventofcode.com/2026/day/6
// Problem: Find the ID of the central light in a square grid described by wire connections.
// Approach: Find the four degree-two corners and use multi-source breadth-first search. The center is the only vertex farthest from its nearest corner.
// Provenance: Project contribution; see contribution credit
// Contribution credit: @its-me-kyro
// Version: 26.7

const fs = require('node:fs');

function solve(text) {
  const graph = new Map();
  function links(node) {
    if (!graph.has(node)) graph.set(node, new Set());
    return graph.get(node);
  }
  for (const line of text.split(/\r?\n/)) {
    if (!line.trim()) continue;
    const [source, destinations] = line.split('-').map(s => s.trim());
    const neighbors = links(source);
    for (const field of destinations.split(',')) {
      const target = field.trim();
      if (!target) continue;
      neighbors.add(target);
      links(target).add(source);
    }
  }

  if (graph.size === 1) return graph.keys().next().value;
  const queue = [...graph.keys()].filter(node => graph.get(node).size === 2);
  if (queue.length !== 4) throw new Error('Expected four corners of a square grid');
  const distances = new Map(queue.map(node => [node, 0]));
  for (let i = 0; i < queue.length; i++) {
    const node = queue[i];
    for (const neighbor of graph.get(node)) {
      if (distances.has(neighbor)) continue;
      distances.set(neighbor, distances.get(node) + 1);
      queue.push(neighbor);
    }
  }
  if (queue.length !== graph.size) throw new Error('The grid is disconnected');
  const last = queue.length - 1;
  if (distances.get(queue[last]) === distances.get(queue[last - 1])) {
    throw new Error('The grid does not have a unique center');
  }
  return queue[last];
}

if (require.main === module) console.log(solve(fs.readFileSync('input.txt', 'utf8')));
