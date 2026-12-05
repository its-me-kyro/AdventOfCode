# 2025 · Day 11: Reactor

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2025/day/11

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A reactor cannot communicate properly with a newly installed server rack. Trace the directed device connections to count the possible signal paths.

## Part 1 — Problem
Count paths from you to out.

### Proposed solution / implementation approach
Memoized DFS on directed acyclic graph with out returning one.

Memoize the total number of paths from each node to the output. The output itself contributes one completed path. On the directed acyclic puzzle graph, add the counts over outgoing edges.

### Expected outcome
A custom directed graph with two routes from you and one qualifying route from svr: 2. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2

## Part 2 — Problem
Count paths from svr to out visiting dac and fft.

### Proposed solution / implementation approach
DP with two-bit visited mask; accept out only when both flags set.

Add two visited bits to the memo key, one for each required node. Reaching the output only counts if both bits are set; this avoids assumptions about which required node is visited first.

### Expected outcome
A custom directed graph with two routes from you and one qualifying route from svr: 1. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
