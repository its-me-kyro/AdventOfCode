# 2015 · Day 16: Aunt Sue

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/16

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A thank-you gift came from one of several relatives. A small set of remembered traits narrows the list, but some readings need a different interpretation.

## Part 1 — Problem
Identify the matching aunt using exact known traits.

### Proposed solution / implementation approach
Parse each partial record and compare all supplied attributes.

Parse only the named traits in each candidate’s record. Compare those values against the targets and ignore every trait not supplied by that candidate.

### Expected outcome
Test case: Custom: exact matches, omitted properties not treated as zero → 4. See the reproducible fixture for the exact input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 21.
  - Case 1: expected 4; actual 4
  - Case 2: expected 21; actual 21
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 21.
  - Case 1: expected 4; actual 4
  - Case 2: expected 21; actual 21
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 21.
  - Case 1: expected 4; actual 4
  - Case 2: expected 21; actual 21

## Part 2 — Problem
Use greater-than for cats/trees and less-than for pomeranians/goldfish.

### Proposed solution / implementation approach
Apply attribute-specific predicates.

Use strict greater-than checks for cats and trees and strict less-than checks for pomeranians and goldfish. Keep equality for other traits. As before, only supplied traits matter.

### Expected outcome
Test case: Custom: strict greater and lower requirements reject exact values → 8. See the reproducible fixture for the exact input.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 8, 21.
  - Case 1: expected 8; actual 8
  - Case 2: expected 21; actual 21
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 8, 21.
  - Case 1: expected 8; actual 8
  - Case 2: expected 21; actual 21
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 8, 21.
  - Case 1: expected 8; actual 8
  - Case 2: expected 21; actual 21

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
