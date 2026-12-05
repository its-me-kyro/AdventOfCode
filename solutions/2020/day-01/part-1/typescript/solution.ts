// 2020 Day 1 Part 1: Report Repair
// Original story: https://adventofcode.com/2020/day/1
// Problem: Find two entries totaling 2020 and multiply.
// Approach: Scan values using complement hash set.
// Provenance: Corrected implementation; original retained in source-original
// Version: 26.5.1

import { readFileSync } from 'node:fs';
const seen = new Set<number>();
for (const n of readFileSync('input.txt','utf8').trim().split(/\s+/).map(Number)) {
  if (seen.has(2020-n)) { console.log(n*(2020-n)); break; }
  seen.add(n);
}
