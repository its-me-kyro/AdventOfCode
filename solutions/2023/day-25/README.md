# 2023 · Day 25: Snowverload

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/25

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The machinery on Snow Island is wired together in a large component network. Find the three wires that separate it into two groups, then multiply their sizes.

## Part 1 — Problem
Find product of component sizes after cutting three edges.

### Proposed solution / implementation approach
Use Stoer-Wagner global min-cut or repeated max-flow; verify cut size three.

Treat each named wire as one undirected edge. Repeatedly build a maximum-adjacency phase using a priority queue, record the cut induced by its last component, and merge the final two components while carrying their sizes and combined weights. The minimum across phases is the exact global minimum cut; check that it uses three wires and multiply the corresponding partition sizes.

### Expected outcome
The public example gives 54. An independent two-clique fixture has a three-wire cut between two groups of five, giving 25.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 25, 30, 36.
  - Case 1: expected 25; actual 25
  - Case 2: expected 30; actual 30
  - Case 3: expected 36; actual 36
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 25, 30, 36.
  - Case 1: expected 25; actual 25
  - Case 2: expected 30; actual 30
  - Case 3: expected 36; actual 36
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 25, 30, 36.
  - Case 1: expected 25; actual 25
  - Case 2: expected 30; actual 30
  - Case 3: expected 36; actual 36

## Part 2 — Problem
Complete event star requirement.

### Proposed solution / implementation approach
No second computational task.

### Expected outcome
Official event completion, not a numeric computation.

### Source code
Not applicable.

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
