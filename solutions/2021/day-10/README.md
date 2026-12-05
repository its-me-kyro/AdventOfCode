# 2021 · Day 10: Syntax Scoring

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/10

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The submarine cannot read its routing instructions because some nested bracket sequences are broken and others are unfinished.

## Part 1 — Problem
Sum scores of corrupted bracket lines.

### Proposed solution / implementation approach
Use stack, detect first mismatching closer.

Scan each line once, stacking opening brackets. A closing bracket must match the latest unmatched opener. Charge the penalty for the first mismatch (including a closer with no opener) and ignore the rest of that line.

### Expected outcome
The published ten-line bracket example has a total corruption score of 26397.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 26397, 25197, 0.
  - Case 1: expected 26397; actual 26397
  - Case 2: expected 25197; actual 25197
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 26397, 25197, 0.
  - Case 1: expected 26397; actual 26397
  - Case 2: expected 25197; actual 25197
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 26397, 25197, 0.
  - Case 1: expected 26397; actual 26397
  - Case 2: expected 25197; actual 25197
  - Case 3: expected 0; actual 0

## Part 2 — Problem
Find median completion score for incomplete lines.

### Proposed solution / implementation approach
For uncorrupted incomplete stack, fold missing closers with score*5+value.

Drop corrupted and already-complete lines. The remaining stack must be closed in reverse order. Accumulate the completion code by repeatedly multiplying by five and adding the next bracket’s value, then sort the scores and take the middle one. All three implementations use exact integers.

### Expected outcome
The same example’s median completion score is 288957.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 288957, 12, 216840434497100886801490560173988342285156.
  - Case 1: expected 288957; actual 288957
  - Case 2: expected 12; actual 12
  - Case 3: expected 216840434497100886801490560173988342285156; actual 216840434497100886801490560173988342285156
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 288957, 12, 216840434497100886801490560173988342285156.
  - Case 1: expected 288957; actual 288957
  - Case 2: expected 12; actual 12
  - Case 3: expected 216840434497100886801490560173988342285156; actual 216840434497100886801490560173988342285156
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 288957, 12, 216840434497100886801490560173988342285156.
  - Case 1: expected 288957; actual 288957
  - Case 2: expected 12; actual 12
  - Case 3: expected 216840434497100886801490560173988342285156; actual 216840434497100886801490560173988342285156

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
