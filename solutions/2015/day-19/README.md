# 2015 · Day 19: Medicine for Rudolph

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/19

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The medicine-making device rewrites parts of a molecule. The first challenge counts one-step possibilities, and the second asks how many synthesis steps are needed.

## Part 1 — Problem
Count distinct molecules after one substitution.

### Proposed solution / implementation approach
Find every occurrence of each rule's left side and collect replacements in a set.

For each rule, find every matching occurrence and replace just that occurrence. Put the generated molecules in a set, because different rules or positions can produce identical results.

### Expected outcome
Test case: H => HO / H => OH / O => HH /  / HOH → 4. See the reproducible fixture for the exact input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 4, 7, 2.
  - Case 1: expected 4; actual 4
  - Case 2: expected 7; actual 7
  - Case 3: expected 2; actual 2
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 4, 7, 2.
  - Case 1: expected 4; actual 4
  - Case 2: expected 7; actual 7
  - Case 3: expected 2; actual 2
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 4, 7, 2.
  - Case 1: expected 4; actual 4
  - Case 2: expected 7; actual 7
  - Case 3: expected 2; actual 2

## Part 2 — Problem
Find fewest substitutions from e to target.

### Proposed solution / implementation approach
Search reverse rules using A* with an admissible length bound; exploit grammar structure only if verified.

Interpret the official single-element left sides as weighted grammar rules. An unchanged matching element costs zero and each original rewrite costs one. A span chart finds the least derivation cost from the start symbol, with cost-preserving binary normalization and unary closure.

### Expected outcome
Test case: e => H / e => O / H => HO / H => OH / O => HH /  / HOH → 3. See the reproducible fixture for the exact input.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 3, 6, 3, 3, 319.
  - Case 1: expected 3; actual 3
  - Case 2: expected 6; actual 6
  - Case 3: expected 3; actual 3
  - Case 4: expected 3; actual 3
  - Case 5: expected 319; actual 319
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 3, 6, 3, 3, 319.
  - Case 1: expected 3; actual 3
  - Case 2: expected 6; actual 6
  - Case 3: expected 3; actual 3
  - Case 4: expected 3; actual 3
  - Case 5: expected 319; actual 319
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 3, 6, 3, 3, 319.
  - Case 1: expected 3; actual 3
  - Case 2: expected 6; actual 6
  - Case 3: expected 3; actual 3
  - Case 4: expected 3; actual 3
  - Case 5: expected 319; actual 319

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
