# 2022 · Day 04: Camp Cleanup

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/4

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Elves have been assigned numbered cleaning sections in pairs. Compare both workers’ assignments to spot cases where one worker’s entire range is covered by the other or where they share any section.

## Part 1 — Problem
Count fully contained assignment intervals.

### Proposed solution / implementation approach
Compare endpoints for either containment direction.

For two inclusive intervals, test whether either begins no later and ends no earlier than the other. Add one for a matching pair, even when the intervals are identical.

### Expected outcome
In the six-pair example, 2 pairs have full containment.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2

## Part 2 — Problem
Count any overlap.

### Proposed solution / implementation approach
Check max starts <= min ends.

An intersection exists if each start is no greater than the opposite end. Sharing just one endpoint is enough because section numbers are inclusive.

### Expected outcome
The same six pairs have 4 intersections, including pairs that touch at an endpoint.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 3.
  - Case 1: expected 4; actual 4
  - Case 2: expected 3; actual 3
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 3.
  - Case 1: expected 4; actual 4
  - Case 2: expected 3; actual 3
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 3.
  - Case 1: expected 4; actual 4
  - Case 2: expected 3; actual 3

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
