# 2022 · Day 11: Monkey in the Middle

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/11

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Several monkeys inspect and pass around items while an observer tries to keep track of their changing worry levels. Identify the pair with the busiest inspection histories.

## Part 1 — Problem
Find product of top two inspection counts after 20 rounds.

### Proposed solution / implementation approach
Simulate item queues, operation and divide-by-three relief, then route by divisibility.

Visit each monkey in ID order. Pop items from the front of its queue, apply its arithmetic operation, divide the result by three rounding down, then append to the chosen destination queue. Multiply the two largest inspection counts.

### Expected outcome
The four-monkey example gives 10605 after 20 rounds.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 10605, 12, 272.
  - Case 1: expected 10605; actual 10605
  - Case 2: expected 12; actual 12; arguments: --rounds 3
  - Case 3: expected 272; actual 272; arguments: --rounds 4
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 10605, 12, 272.
  - Case 1: expected 10605; actual 10605
  - Case 2: expected 12; actual 12; arguments: --rounds 3
  - Case 3: expected 272; actual 272; arguments: --rounds 4
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 10605, 12, 272.
  - Case 1: expected 10605; actual 10605
  - Case 2: expected 12; actual 12; arguments: --rounds 3
  - Case 3: expected 272; actual 272; arguments: --rounds 4

## Part 2 — Problem
Run 10000 rounds without relief.

### Proposed solution / implementation approach
Reduce worry values modulo LCM of divisors, preserving tests.

Keep the same queue schedule but no longer divide by three. Addition and multiplication preserve congruences: Python and JavaScript reduce by the divisors’ least common multiple, while C++ tracks an exact residue for each divisor. Both preserve each routing decision across 10,000 rounds.

### Expected outcome
The same notes give 2713310158 after 10,000 rounds without relief.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 2713310158, 50, 340.
  - Case 1: expected 2713310158; actual 2713310158
  - Case 2: expected 50; actual 50; arguments: --rounds 5
  - Case 3: expected 340; actual 340; arguments: --rounds 4
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 2713310158, 50, 340.
  - Case 1: expected 2713310158; actual 2713310158
  - Case 2: expected 50; actual 50; arguments: --rounds 5
  - Case 3: expected 340; actual 340; arguments: --rounds 4
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 2713310158, 50, 340.
  - Case 1: expected 2713310158; actual 2713310158
  - Case 2: expected 50; actual 50; arguments: --rounds 5
  - Case 3: expected 340; actual 340; arguments: --rounds 4

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
