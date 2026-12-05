# 2018 · Day 12: Subterranean Sustainability

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/12

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A grower under the North Pole planted a row of pots. Their local growing notes tell which patterns keep or produce a plant at the next generation.

## Part 1 — Problem
Find sum of occupied pot indices after 20 generations.

### Proposed solution / implementation approach
Use sparse set and five-cell rules.

Keep a set of occupied integer pot positions. Only pots one or two steps from an existing plant, or already occupied, can matter for the puzzle's rules. Evaluate the five-cell windows simultaneously and sum the live indices after twenty rounds.

### Expected outcome
The public plant-note sample gives an index sum of 325 after 20 generations.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 325, 20, 0.
  - Case 1: expected 325; actual 325
  - Case 2: expected 20; actual 20
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 325, 20, 0.
  - Case 1: expected 325; actual 325
  - Case 2: expected 20; actual 20
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 325, 20, 0.
  - Case 1: expected 325; actual 325
  - Case 2: expected 20; actual 20
  - Case 3: expected 0; actual 0

## Part 2 — Problem
Evaluate 50 billion generations.

### Proposed solution / implementation approach
Detect normalized shape repetition and extrapolate displacement and score.

Use the same transition, keyed by the list of positions relative to its leftmost plant. If a normalized shape comes back, the rules imply that the same period and translation repeat. Jump by entire periods, then calculate the leftover generations explicitly. This handles longer cycles, not just fixed daily drift.

### Expected outcome
With one plant at index zero and only the .#... rule producing a plant, it shifts one position right each round and the sum is 50000000000.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 50000000000, 0, -246.
  - Case 1: expected 50000000000; actual 50000000000
  - Case 2: expected 0; actual 0
  - Case 3: expected -246; actual -246; arguments: --generations 500
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 50000000000, 0, -246.
  - Case 1: expected 50000000000; actual 50000000000
  - Case 2: expected 0; actual 0
  - Case 3: expected -246; actual -246; arguments: --generations 500
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 50000000000, 0, -246.
  - Case 1: expected 50000000000; actual 50000000000
  - Case 2: expected 0; actual 0
  - Case 3: expected -246; actual -246; arguments: --generations 500

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
