// 2026 Day 6 Part 2: Obscured Airfield
// Original story: https://adventofcode.com/2026/day/6
// Problem: Use the known positions of lights 1, 2 and 3 to find the coordinates of light 2026.
// Approach: Use distances from two neighboring corners to assign local grid coordinates. Test the eight orientations and translate to match the known positions.
// Provenance: Project contribution; see contribution credit
// Contribution credit: @its-me-kyro
// Version: 26.9

const fs = require('node:fs');

function parse(text) {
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

  return graph;
}

function distances(graph, start) {
  const result = new Map([[start, 0]]);
  const queue = [start];
  for (let i = 0; i < queue.length; i++) {
    const node = queue[i];
    for (const neighbor of graph.get(node)) {
      if (result.has(neighbor)) continue;
      result.set(neighbor, result.get(node) + 1);
      queue.push(neighbor);
    }
  }
  return result;
}

function solve(text, target = '2026', anchors = [['1', 47, 30], ['2', 29, 59], ['3', 56, 35]]) {
  const graph = parse(text);
  const side = Math.sqrt(graph.size);
  const corners = [...graph.keys()].filter(node => graph.get(node).size === 2);
  if (!Number.isInteger(side) || corners.length !== 4) {
    throw new Error('Expected a square grid with four corners');
  }
  const steps = side - 1;
  const first = distances(graph, corners[0]);
  if (first.size !== graph.size) throw new Error('The grid is disconnected');
  const adjacent = corners.slice(1).find(node => first.get(node) === steps);
  if (adjacent === undefined) throw new Error('No adjacent corner found');
  const second = distances(graph, adjacent);
  function relative(node) {
    const x = (first.get(node) - second.get(node) + steps) / 2;
    const y = first.get(node) - x;
    if (!Number.isInteger(x) || x < 0 || y < 0 || x > steps || y > steps) {
      throw new Error('Distance pair does not fit a square grid');
    }
    return [x, y];
  }

  const [ref, rx, ry] = anchors[0];
  const [ox, oy] = relative(ref);
  const point = relative(target);
  const diffs = anchors.slice(1).map(([node, x, y]) => [relative(node), x, y]);
  const results = new Set();
  for (const swap of [false, true]) for (const sx of [-1, 1]) for (const sy of [-1, 1]) {
    function locate([x, y]) {
      let dx = x - ox, dy = y - oy;
      if (swap) [dx, dy] = [dy, dx];
      return [rx + sx * dx, ry + sy * dy];
    }
    if (diffs.every(([local, x, y]) => {
      const [actualX, actualY] = locate(local);
      return actualX === x && actualY === y;
    })) results.add(locate(point).join(','));
  }
  if (results.size !== 1) throw new Error('The given anchors do not locate the target uniquely');
  return results.values().next().value;
}

if (require.main === module) {
  const text = fs.readFileSync('input.txt', 'utf8');
  const [target, ...args] = process.argv.slice(2);
  const anchors = args.length ? args.map(arg => {
    const [node, x, y] = arg.split(':');
    return [node, Number(x), Number(y)];
  }) : undefined;
  console.log(solve(text, target, anchors));
}
