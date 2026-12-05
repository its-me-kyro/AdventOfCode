# 2019 · Day 14: Space Stoichiometry

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/14

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The spacecraft needs fuel, and local chemistry can turn mined ore into intermediate materials. To plan the trip, the crew must work out the ore cost and then decide how much fuel its stockpile can support.

## Part 1 — Problem
Find ORE for one FUEL.

### Proposed solution / implementation approach
Expand chemical demand using ceil batches and surplus inventory until only ORE remains.

Start by requesting one FUEL. For each chemical, take any leftover units first, then round its unmet demand up to whole reaction batches. Record excess output as new leftovers, and expand the ingredients needed by each batch. The terminal ORE requests add directly to the ore cost.

### Expected outcome
The six-reaction example starting with a ten-unit A batch requires 31 ORE for 1 FUEL.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 31, 6, 13312.
  - Case 1: expected 31; actual 31
  - Case 2: expected 6; actual 6
  - Case 3: expected 13312; actual 13312
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 31, 6, 13312.
  - Case 1: expected 31; actual 31
  - Case 2: expected 6; actual 6
  - Case 3: expected 13312; actual 13312
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 31, 6, 13312.
  - Case 1: expected 31; actual 31
  - Case 2: expected 6; actual 6
  - Case 3: expected 13312; actual 13312

## Part 2 — Problem
Maximize fuel for trillion ORE.

### Proposed solution / implementation approach
Binary search monotone ore-cost function.

The ore cost cannot decrease as the fuel target increases. Double an upper bound until that amount is unaffordable, then use binary search to find the greatest affordable quantity. Each cost calculation uses its own inventory.

### Expected outcome
In the larger published example, a budget of 1,000,000,000,000 ORE yields 82,892,753 FUEL.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 2, 4, 0, 82892753.
  - Case 1: expected 2; actual 2; arguments: --budget 62
  - Case 2: expected 4; actual 4; arguments: --budget 19
  - Case 3: expected 0; actual 0; arguments: --budget 5
  - Case 4: expected 82892753; actual 82892753
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 2, 4, 0, 82892753.
  - Case 1: expected 2; actual 2; arguments: --budget 62
  - Case 2: expected 4; actual 4; arguments: --budget 19
  - Case 3: expected 0; actual 0; arguments: --budget 5
  - Case 4: expected 82892753; actual 82892753
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 2, 4, 0, 82892753.
  - Case 1: expected 2; actual 2; arguments: --budget 62
  - Case 2: expected 4; actual 4; arguments: --budget 19
  - Case 3: expected 0; actual 0; arguments: --budget 5
  - Case 4: expected 82892753; actual 82892753

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
