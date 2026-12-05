# 2022 · Day 06: Tuning Trouble

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/6

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
You’re reading a communication signal and need to find where its start markers finish. The longer marker uses the same distinct-character rule.

## Part 1 — Problem
Find first four distinct consecutive characters.

### Proposed solution / implementation approach
Sliding window with frequency map; return ending index when unique count four.

Keep a map from each character to its latest index. On a repeated character inside the current suffix, advance the suffix start past the earlier copy. Return the one-based ending position of the first suffix of at least four distinct characters.

### Expected outcome
The stream mjqjpqmgbljsphdztnvjfqwrcgsmlb reaches a four-character marker at position 7.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 7, 5, 6, 10, 11, -1, 4, 8.
  - Case 1: expected 7; actual 7
  - Case 2: expected 5; actual 5
  - Case 3: expected 6; actual 6
  - Case 4: expected 10; actual 10
  - Case 5: expected 11; actual 11
  - Case 6: expected -1; actual -1
  - Case 7: expected 4; actual 4
  - Case 8: expected 8; actual 8
- JavaScript: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 7, 5, 6, 10, 11, -1, 4, 8.
  - Case 1: expected 7; actual 7
  - Case 2: expected 5; actual 5
  - Case 3: expected 6; actual 6
  - Case 4: expected 10; actual 10
  - Case 5: expected 11; actual 11
  - Case 6: expected -1; actual -1
  - Case 7: expected 4; actual 4
  - Case 8: expected 8; actual 8
- C++: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 7, 5, 6, 10, 11, -1, 4, 8.
  - Case 1: expected 7; actual 7
  - Case 2: expected 5; actual 5
  - Case 3: expected 6; actual 6
  - Case 4: expected 10; actual 10
  - Case 5: expected 11; actual 11
  - Case 6: expected -1; actual -1
  - Case 7: expected 4; actual 4
  - Case 8: expected 8; actual 8

## Part 2 — Problem
Find first fourteen distinct characters.

### Proposed solution / implementation approach
Reuse window with length fourteen.

Use the same scan with a fourteen-character threshold. This visits each character once and avoids repeatedly rebuilding a set. The implementation returns −1 when a custom stream has no marker.

### Expected outcome
The same stream reaches a fourteen-character marker at position 19.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 19, 23, 23, 29, 26, -1, 14, 18.
  - Case 1: expected 19; actual 19
  - Case 2: expected 23; actual 23
  - Case 3: expected 23; actual 23
  - Case 4: expected 29; actual 29
  - Case 5: expected 26; actual 26
  - Case 6: expected -1; actual -1
  - Case 7: expected 14; actual 14
  - Case 8: expected 18; actual 18
- JavaScript: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 19, 23, 23, 29, 26, -1, 14, 18.
  - Case 1: expected 19; actual 19
  - Case 2: expected 23; actual 23
  - Case 3: expected 23; actual 23
  - Case 4: expected 29; actual 29
  - Case 5: expected 26; actual 26
  - Case 6: expected -1; actual -1
  - Case 7: expected 14; actual 14
  - Case 8: expected 18; actual 18
- C++: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 19, 23, 23, 29, 26, -1, 14, 18.
  - Case 1: expected 19; actual 19
  - Case 2: expected 23; actual 23
  - Case 3: expected 23; actual 23
  - Case 4: expected 29; actual 29
  - Case 5: expected 26; actual 26
  - Case 6: expected -1; actual -1
  - Case 7: expected 14; actual 14
  - Case 8: expected 18; actual 18

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
