// 2017 Day 7 Part 2: Recursive Circus
// Original story: https://adventofcode.com/2017/day/7
// Problem: Find corrected weight of unbalanced node.
// Approach: Postorder subtree sums; descend into odd-weight child and adjust its own weight.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const input = require('fs').readFileSync('input.txt', 'utf8');
const nodes = new Map(), parents = new Map();
for (const line of input.split(/\r?\n/).filter(l => l.trim())) {
  const m = /^\s*(\w+)\s+\((\d+)\)(?:\s*->\s*(.*?))?\s*$/.exec(line);
  if (!m || nodes.has(m[1])) throw new Error('Invalid or repeated node');
  const children = m[3] ? m[3].split(',').map(c => c.trim()) : [];
  nodes.set(m[1], { weight: BigInt(m[2]), children });
  for (const c of children) {
    if (parents.has(c)) throw new Error('Two parents for one node');
    parents.set(c, m[1]);
  }
}
const roots = [...nodes.keys()].filter(n => !parents.has(n));
if (roots.length !== 1) throw new Error('Expected one root');
const root = roots[0], order = [root], visited = new Set(order);
for (const n of order) for (const c of nodes.get(n).children) {
  if (!nodes.has(c) || visited.has(c)) throw new Error('Invalid tree');
  visited.add(c);
  order.push(c);
}
if (visited.size !== nodes.size) throw new Error('Disconnected tree');
if (PART === 1) console.log(root);
else {
  for (const n of order.reverse()) {
    const node = nodes.get(n), cs = node.children.map(c => nodes.get(c));
    node.total = cs.reduce((s, c) => s + c.total, node.weight);
    node.bad = cs.reduce((s, c) => s + c.bad, Number(new Set(cs.map(c => c.total)).size > 1));
  }
  // A single edit must impose the same nonzero delta along every affected ancestor.
  const agenda = [[root, null]], solutions = [];
  while (agenda.length) {
    const [n, needed] = agenda.pop(), { weight, children, bad } = nodes.get(n);
    if (needed !== null && needed !== 0n && !bad && weight + needed >= 0n) solutions.push(weight + needed);
    const sums = new Map();
    let badChildren = 0;
    for (const c of children) {
      const child = nodes.get(c);
      sums.set(child.total, (sums.get(child.total) || 0) + 1);
      badChildren += child.bad;
    }
    for (const c of children) {
      const { total: own, bad: childBad } = nodes.get(c);
      if (badChildren !== childBad) continue;
      if (children.length === 1) { agenda.push([c, needed]); continue; }
      if (sums.size > 2 || (sums.size === 2 && sums.get(own) > 1)) continue;
      const other = [...sums.keys()].find(t => t !== own) ?? own;
      const delta = other - own;
      if (delta !== 0n && (needed === null || needed === delta)) agenda.push([c, delta]);
    }
  }
  if (solutions.length !== 1) throw new Error('Expected one correction, found ' + solutions.length);
  console.log(solutions[0].toString());
}
