# 2024 · Day 11: Plutonian Pebbles

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/11

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The expedition comes across numbered stones that change after each blink, sometimes splitting into two.

## Part 1 — Problem
Count stones after 25 blinks.

### Proposed solution / implementation approach
Apply 0→1, split even digit lengths, otherwise multiply by 2024 using frequency map.

Count descendants for 25 steps. Cache by the engraving and how many steps remain. Zero becomes one; an even number of decimal digits splits into two normalized halves; an odd number of digits is multiplied by 2024. Count both halves even when their values are identical.

### Expected outcome
The published starting pair 125 and 17 yields 55312 stones after 25 blinks in all three implementations.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 55312, 7, 82, 61, 3.
  - Case 1: expected 55312; actual 55312
  - Case 2: expected 7; actual 7; arguments: --blinks 1
  - Case 3: expected 82; actual 82; arguments: --blinks 7
  - Case 4: expected 61; actual 61; arguments: --blinks 11
  - Case 5: expected 3; actual 3; arguments: --blinks 0
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 55312, 7, 82, 61, 3.
  - Case 1: expected 55312; actual 55312
  - Case 2: expected 7; actual 7; arguments: --blinks 1
  - Case 3: expected 82; actual 82; arguments: --blinks 7
  - Case 4: expected 61; actual 61; arguments: --blinks 11
  - Case 5: expected 3; actual 3; arguments: --blinks 0
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 55312, 7, 82, 61, 3.
  - Case 1: expected 55312; actual 55312
  - Case 2: expected 7; actual 7; arguments: --blinks 1
  - Case 3: expected 82; actual 82; arguments: --blinks 7
  - Case 4: expected 61; actual 61; arguments: --blinks 11
  - Case 5: expected 3; actual 3; arguments: --blinks 0

## Part 2 — Problem
Count after 75 blinks.

### Proposed solution / implementation approach
Memoize descendant counts by stone value and remaining steps or reuse frequency maps.

Apply the same recurrence for 75 blinks. Keep exact integers for both engravings and totals; the standard C++ implementation uses decimal strings and elementary addition/multiplication. Counting with cached states avoids materializing a rapidly growing row of stones.

### Expected outcome
The same pair yields 65601038650482 after 75 blinks. Separate short fixtures verify leading zero normalization and arbitrary-size engravings.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 65601038650482, 7, 82, 61, 3.
  - Case 1: expected 65601038650482; actual 65601038650482
  - Case 2: expected 7; actual 7; arguments: --blinks 1
  - Case 3: expected 82; actual 82; arguments: --blinks 7
  - Case 4: expected 61; actual 61; arguments: --blinks 11
  - Case 5: expected 3; actual 3; arguments: --blinks 0
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 65601038650482, 7, 82, 61, 3.
  - Case 1: expected 65601038650482; actual 65601038650482
  - Case 2: expected 7; actual 7; arguments: --blinks 1
  - Case 3: expected 82; actual 82; arguments: --blinks 7
  - Case 4: expected 61; actual 61; arguments: --blinks 11
  - Case 5: expected 3; actual 3; arguments: --blinks 0
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 65601038650482, 7, 82, 61, 3.
  - Case 1: expected 65601038650482; actual 65601038650482
  - Case 2: expected 7; actual 7; arguments: --blinks 1
  - Case 3: expected 82; actual 82; arguments: --blinks 7
  - Case 4: expected 61; actual 61; arguments: --blinks 11
  - Case 5: expected 3; actual 3; arguments: --blinks 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
