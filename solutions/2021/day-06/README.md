# 2021 · Day 06: Lanternfish

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/6

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The submarine is observing lanternfish whose timers determine when they spawn. The population quickly becomes too large to follow one animal at a time.

## Part 1 — Problem
Find population after 80 days.

### Proposed solution / implementation approach
Track counts by timer; shift buckets and add births to timers six and eight.

Count how many fish have each timer from zero through eight. On each day shift those counts down, add the former zero bucket to timer six for the parents, and assign it to timer eight for the offspring. Sum the buckets after 80 days.

### Expected outcome
The starting timers 3,4,3,1,2 produce 5934 fish after 80 days.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 5934, 26, 3, 5, 405938871462066842.
  - Case 1: expected 5934; actual 5934
  - Case 2: expected 26; actual 26; arguments: --days 18
  - Case 3: expected 3; actual 3; arguments: --days 0
  - Case 4: expected 5; actual 5; arguments: --days 1
  - Case 5: expected 405938871462066842; actual 405938871462066842; arguments: --days 450
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 5934, 26, 3, 5, 405938871462066842.
  - Case 1: expected 5934; actual 5934
  - Case 2: expected 26; actual 26; arguments: --days 18
  - Case 3: expected 3; actual 3; arguments: --days 0
  - Case 4: expected 5; actual 5; arguments: --days 1
  - Case 5: expected 405938871462066842; actual 405938871462066842; arguments: --days 450
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 5934, 26, 3, 5, 405938871462066842.
  - Case 1: expected 5934; actual 5934
  - Case 2: expected 26; actual 26; arguments: --days 18
  - Case 3: expected 3; actual 3; arguments: --days 0
  - Case 4: expected 5; actual 5; arguments: --days 1
  - Case 5: expected 405938871462066842; actual 405938871462066842; arguments: --days 450

## Part 2 — Problem
Find population after 256 days.

### Proposed solution / implementation approach
Run same constant-size bucket model longer.

Reuse the same nine counters for 256 days. This keeps memory constant even when the numbers become large. Python and JavaScript use arbitrary-precision counts; C++ uses checked unsigned 64-bit counters, sufficient for the intended puzzle data. The optional days override runs the very same model on smaller custom examples.

### Expected outcome
The same starting timers produce 26984457539 fish after 256 days.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 26984457539, 26, 3, 5, 405938871462066842.
  - Case 1: expected 26984457539; actual 26984457539
  - Case 2: expected 26; actual 26; arguments: --days 18
  - Case 3: expected 3; actual 3; arguments: --days 0
  - Case 4: expected 5; actual 5; arguments: --days 1
  - Case 5: expected 405938871462066842; actual 405938871462066842; arguments: --days 450
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 26984457539, 26, 3, 5, 405938871462066842.
  - Case 1: expected 26984457539; actual 26984457539
  - Case 2: expected 26; actual 26; arguments: --days 18
  - Case 3: expected 3; actual 3; arguments: --days 0
  - Case 4: expected 5; actual 5; arguments: --days 1
  - Case 5: expected 405938871462066842; actual 405938871462066842; arguments: --days 450
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 26984457539, 26, 3, 5, 405938871462066842.
  - Case 1: expected 26984457539; actual 26984457539
  - Case 2: expected 26; actual 26; arguments: --days 18
  - Case 3: expected 3; actual 3; arguments: --days 0
  - Case 4: expected 5; actual 5; arguments: --days 1
  - Case 5: expected 405938871462066842; actual 405938871462066842; arguments: --days 450

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
