# 2024 · Day 23: LAN Party

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/23

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An expedition computer lists pairwise links between machines. Use the links to identify certain triangles and to find the largest mutually connected group.

## Part 1 — Problem
Count triangles containing a t-prefixed computer.

### Proposed solution / implementation approach
Intersect neighbor sets for ordered edges, count each triangle once.

Model connections as undirected adjacency sets. For each ordered pair of adjacent labels, intersect their neighbor sets and only visit the candidates larger than both. This counts each triangle once; keep those with at least one label starting with t.

### Expected outcome
A custom four-node clique and a disconnected triangle with three t-prefixed labels yield one qualifying triangle.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 13 reproducible sample/custom case(s) passed; expected output(s): 1, 2, 0, 0, 3, 0, 1, 6, 15, 11, 14, 33, 18.
  - Case 1: expected 1; actual 1
  - Case 2: expected 2; actual 2
  - Case 3: expected 0; actual 0
  - Case 4: expected 0; actual 0
  - Case 5: expected 3; actual 3
  - Case 6: expected 0; actual 0
  - Case 7: expected 1; actual 1
  - Case 8: expected 6; actual 6
  - Case 9: expected 15; actual 15
  - Case 10: expected 11; actual 11
  - Case 11: expected 14; actual 14
  - Case 12: expected 33; actual 33
  - Case 13: expected 18; actual 18
- JavaScript: sample-tested — 13 reproducible sample/custom case(s) passed; expected output(s): 1, 2, 0, 0, 3, 0, 1, 6, 15, 11, 14, 33, 18.
  - Case 1: expected 1; actual 1
  - Case 2: expected 2; actual 2
  - Case 3: expected 0; actual 0
  - Case 4: expected 0; actual 0
  - Case 5: expected 3; actual 3
  - Case 6: expected 0; actual 0
  - Case 7: expected 1; actual 1
  - Case 8: expected 6; actual 6
  - Case 9: expected 15; actual 15
  - Case 10: expected 11; actual 11
  - Case 11: expected 14; actual 14
  - Case 12: expected 33; actual 33
  - Case 13: expected 18; actual 18
- C++: sample-tested — 13 reproducible sample/custom case(s) passed; expected output(s): 1, 2, 0, 0, 3, 0, 1, 6, 15, 11, 14, 33, 18.
  - Case 1: expected 1; actual 1
  - Case 2: expected 2; actual 2
  - Case 3: expected 0; actual 0
  - Case 4: expected 0; actual 0
  - Case 5: expected 3; actual 3
  - Case 6: expected 0; actual 0
  - Case 7: expected 1; actual 1
  - Case 8: expected 6; actual 6
  - Case 9: expected 15; actual 15
  - Case 10: expected 11; actual 11
  - Case 11: expected 14; actual 14
  - Case 12: expected 33; actual 33
  - Case 13: expected 18; actual 18

## Part 2 — Problem
Find largest clique and output sorted names.

### Proposed solution / implementation approach
Use Bron-Kerbosch with pivoting and branch-and-bound.

Use pivoted Bron–Kerbosch search over the current clique, possible additions, and previously considered additions. Discard branches whose possible size cannot reach the best result, and only record maximal cliques. Sort the winning labels before joining them; an equal-size custom tie is broken lexicographically.

### Expected outcome
The same graph has a unique largest clique and yields aa,ab,ac,ad.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 13 reproducible sample/custom case(s) passed; expected output(s): aa,ab,ac,ad, a,b,t, t, t4,x1, t4,t6,x1, t4,t7, t4,t5,t6, t4,t5,t6,x2, t4,t6,x2,x3, t4,t5,t6,x2, t4,t5,t6,x0, t5,t6,t8,x2,x3, t4,x0,x1,x2,x3.
  - Case 1: expected aa,ab,ac,ad; actual aa,ab,ac,ad
  - Case 2: expected a,b,t; actual a,b,t
  - Case 3: expected t; actual t
  - Case 4: expected t4,x1; actual t4,x1
  - Case 5: expected t4,t6,x1; actual t4,t6,x1
  - Case 6: expected t4,t7; actual t4,t7
  - Case 7: expected t4,t5,t6; actual t4,t5,t6
  - Case 8: expected t4,t5,t6,x2; actual t4,t5,t6,x2
  - Case 9: expected t4,t6,x2,x3; actual t4,t6,x2,x3
  - Case 10: expected t4,t5,t6,x2; actual t4,t5,t6,x2
  - Case 11: expected t4,t5,t6,x0; actual t4,t5,t6,x0
  - Case 12: expected t5,t6,t8,x2,x3; actual t5,t6,t8,x2,x3
  - Case 13: expected t4,x0,x1,x2,x3; actual t4,x0,x1,x2,x3
- JavaScript: sample-tested — 13 reproducible sample/custom case(s) passed; expected output(s): aa,ab,ac,ad, a,b,t, t, t4,x1, t4,t6,x1, t4,t7, t4,t5,t6, t4,t5,t6,x2, t4,t6,x2,x3, t4,t5,t6,x2, t4,t5,t6,x0, t5,t6,t8,x2,x3, t4,x0,x1,x2,x3.
  - Case 1: expected aa,ab,ac,ad; actual aa,ab,ac,ad
  - Case 2: expected a,b,t; actual a,b,t
  - Case 3: expected t; actual t
  - Case 4: expected t4,x1; actual t4,x1
  - Case 5: expected t4,t6,x1; actual t4,t6,x1
  - Case 6: expected t4,t7; actual t4,t7
  - Case 7: expected t4,t5,t6; actual t4,t5,t6
  - Case 8: expected t4,t5,t6,x2; actual t4,t5,t6,x2
  - Case 9: expected t4,t6,x2,x3; actual t4,t6,x2,x3
  - Case 10: expected t4,t5,t6,x2; actual t4,t5,t6,x2
  - Case 11: expected t4,t5,t6,x0; actual t4,t5,t6,x0
  - Case 12: expected t5,t6,t8,x2,x3; actual t5,t6,t8,x2,x3
  - Case 13: expected t4,x0,x1,x2,x3; actual t4,x0,x1,x2,x3
- C++: sample-tested — 13 reproducible sample/custom case(s) passed; expected output(s): aa,ab,ac,ad, a,b,t, t, t4,x1, t4,t6,x1, t4,t7, t4,t5,t6, t4,t5,t6,x2, t4,t6,x2,x3, t4,t5,t6,x2, t4,t5,t6,x0, t5,t6,t8,x2,x3, t4,x0,x1,x2,x3.
  - Case 1: expected aa,ab,ac,ad; actual aa,ab,ac,ad
  - Case 2: expected a,b,t; actual a,b,t
  - Case 3: expected t; actual t
  - Case 4: expected t4,x1; actual t4,x1
  - Case 5: expected t4,t6,x1; actual t4,t6,x1
  - Case 6: expected t4,t7; actual t4,t7
  - Case 7: expected t4,t5,t6; actual t4,t5,t6
  - Case 8: expected t4,t5,t6,x2; actual t4,t5,t6,x2
  - Case 9: expected t4,t6,x2,x3; actual t4,t6,x2,x3
  - Case 10: expected t4,t5,t6,x2; actual t4,t5,t6,x2
  - Case 11: expected t4,t5,t6,x0; actual t4,t5,t6,x0
  - Case 12: expected t5,t6,t8,x2,x3; actual t5,t6,t8,x2,x3
  - Case 13: expected t4,x0,x1,x2,x3; actual t4,x0,x1,x2,x3

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
