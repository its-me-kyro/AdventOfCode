# 2026 · Day 04: Perilous Pier

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2026/day/4

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
At a secret port, the crew needs to locate a shipment of parabolas. Storm-damaged container labels must be restored with a printer that charges per instruction.

## Part 1 — Problem
Sum shortest repeating patterns compatible with damaged barcodes.

### Proposed solution / implementation approach
For each length k, check known characters in each residue class modulo k agree; return first valid k per barcode and sum.

A proposed instruction length assigns each visible color to its position modulo that length. If two different known colors land at the same position, that length cannot work. Find the smallest valid length separately for each barcode.

### Expected outcome
Independent grouping by residue for each barcode: output 8. See the reproducible custom fixture for input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Corrected from uploaded static archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 6, 5, 8.
  - Case 1: expected 6; actual 6
  - Case 2: expected 5; actual 5
  - Case 3: expected 8; actual 8
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 6, 5, 8.
  - Case 1: expected 6; actual 6
  - Case 2: expected 5; actual 5
  - Case 3: expected 8; actual 8
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 6, 5, 8.
  - Case 1: expected 6; actual 6
  - Case 2: expected 5; actual 5
  - Case 3: expected 8; actual 8

## Part 2 — Problem
Find shortest pattern compatible with concatenated barcodes.

### Proposed solution / implementation approach
Join lines then apply same residue test; accelerate by marking all conflicting index distances and rejecting their divisors.

Treat the input rows as one contiguous barcode. If two different known colors occur at distance D, every divisor of D is an invalid period. Mark those periods and select the shortest remaining one.

### Expected outcome
Independent grouping by residue for the joined barcode: output 14. See the reproducible custom fixture for input.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Corrected from uploaded static archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 3, 3, 14.
  - Case 1: expected 3; actual 3
  - Case 2: expected 3; actual 3
  - Case 3: expected 14; actual 14
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 3, 3, 14.
  - Case 1: expected 3; actual 3
  - Case 2: expected 3; actual 3
  - Case 3: expected 14; actual 14
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 3, 3, 14.
  - Case 1: expected 3; actual 3
  - Case 2: expected 3; actual 3
  - Case 3: expected 14; actual 14

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
