# 2024 · Day 21: Keypad Conundrum

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/21

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Multiple remote-controlled arms stand between you and a door keypad. Enter each code with the fewest possible physical button presses.

## Part 1 — Problem
Find complexity of codes through nested robot keypads.

### Proposed solution / implementation approach
Enumerate shortest valid keypad paths avoiding gaps, recursively compute cost on next directional keypad.

Begin with a unit cost for physically pressing any directional key. Recursively build the directional transition costs: weight each move by the cost of moving the controller’s last key to the requested key, then add the cost of activating. After building two controller layers, compute numeric-keypad transition costs the same way and multiply each code’s press count by its numeric prefix.

### Expected outcome
The five public codes give total complexity 126384 using two directional layers.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 126384, 130, 38346, 11127, 85198.
  - Case 1: expected 126384; actual 126384
  - Case 2: expected 130; actual 130; arguments: --layers 0
  - Case 3: expected 38346; actual 38346; arguments: --layers 1
  - Case 4: expected 11127; actual 11127; arguments: --layers 2
  - Case 5: expected 85198; actual 85198
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 126384, 130, 38346, 11127, 85198.
  - Case 1: expected 126384; actual 126384
  - Case 2: expected 130; actual 130; arguments: --layers 0
  - Case 3: expected 38346; actual 38346; arguments: --layers 1
  - Case 4: expected 11127; actual 11127; arguments: --layers 2
  - Case 5: expected 85198; actual 85198
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 126384, 130, 38346, 11127, 85198.
  - Case 1: expected 126384; actual 126384
  - Case 2: expected 130; actual 130; arguments: --layers 0
  - Case 3: expected 38346; actual 38346; arguments: --layers 1
  - Case 4: expected 11127; actual 11127; arguments: --layers 2
  - Case 5: expected 85198; actual 85198

## Part 2 — Problem
Use 25 directional robots.

### Proposed solution / implementation approach
Memoize transition cost by keypad, from/to key and depth; multiply minimal length by numeric code.

Build twenty-five controller layers rather than two. Weighted shortest paths use the current pad position plus the previous controller key as state. This accounts for alternate movement orders without constructing the exponentially long command stream.

### Expected outcome
Independently evaluated at twenty-five directional layers, those five codes give 154115708116294.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 154115708116294, 130, 38346, 11127, 104483613372658.
  - Case 1: expected 154115708116294; actual 154115708116294
  - Case 2: expected 130; actual 130; arguments: --layers 0
  - Case 3: expected 38346; actual 38346; arguments: --layers 1
  - Case 4: expected 11127; actual 11127; arguments: --layers 2
  - Case 5: expected 104483613372658; actual 104483613372658
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 154115708116294, 130, 38346, 11127, 104483613372658.
  - Case 1: expected 154115708116294; actual 154115708116294
  - Case 2: expected 130; actual 130; arguments: --layers 0
  - Case 3: expected 38346; actual 38346; arguments: --layers 1
  - Case 4: expected 11127; actual 11127; arguments: --layers 2
  - Case 5: expected 104483613372658; actual 104483613372658
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 154115708116294, 130, 38346, 11127, 104483613372658.
  - Case 1: expected 154115708116294; actual 154115708116294
  - Case 2: expected 130; actual 130; arguments: --layers 0
  - Case 3: expected 38346; actual 38346; arguments: --layers 1
  - Case 4: expected 11127; actual 11127; arguments: --layers 2
  - Case 5: expected 104483613372658; actual 104483613372658

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
