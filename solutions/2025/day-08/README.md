# 2025 · Day 08: Playground

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2025/day/8

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Elves in a large underground playground are hanging lights between electrical boxes. Work out how the closest boxes form connected circuits.

## Part 1 — Problem
Connect nearest junction-box pairs and multiply three largest circuit sizes.

### Proposed solution / implementation approach
Sort all pairwise squared Euclidean distances, process first required number of pairs using union-find (including redundant pairs).

Sort the box pairs by squared distance. Process the prescribed number of pairs with a disjoint-set structure, even if a pair already belongs to the same circuit. Multiply the three largest resulting circuit sizes.

### Expected outcome
Four collinear boxes; Part 1 uses one candidate pair for this custom test: 2. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2; arguments: --pairs 1
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2; arguments: --pairs 1
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2; arguments: --pairs 1

## Part 2 — Problem
Connect until all boxes form one circuit, multiply X coordinates of last connection.

### Proposed solution / implementation approach
Continue Kruskal union operations until one component remains and return product for successful final edge.

Keep processing pairs until one circuit remains. Only a successful merge decreases the number of circuits; multiply the requested coordinate values of the last pair that merged two circuits.

### Expected outcome
Four collinear boxes; Part 1 uses one candidate pair for this custom test: 300. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 300.
  - Case 1: expected 300; actual 300
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 300.
  - Case 1: expected 300; actual 300
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 300.
  - Case 1: expected 300; actual 300

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
