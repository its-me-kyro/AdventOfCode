# 2016 · Day 18: Like a Rogue

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/18

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A corridor starts with one visible row of safe and trapped tiles. The remaining floor can be predicted from neighboring tiles in each preceding row.

## Part 1 — Problem
Count safe tiles in 40 rows.

### Proposed solution / implementation approach
Next traps occur when left and right differ; treat boundaries as safe.

All four trap patterns occur exactly when the left and right neighbors differ; the center has no effect. Generate each next row with XOR, count safe tiles as you go, and treat space outside the row as safe. The starting row counts toward the 40 rows.

### Expected outcome
The sample start .^^.^.^^^^ gives 38 safe tiles with --rows 10.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 38, 6, 39, 148.
  - Case 1: expected 38; actual 38; arguments: --rows 10
  - Case 2: expected 6; actual 6; arguments: --rows 3
  - Case 3: expected 39; actual 39
  - Case 4: expected 148; actual 148; arguments: --rows 43
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 38, 6, 39, 148.
  - Case 1: expected 38; actual 38; arguments: --rows 10
  - Case 2: expected 6; actual 6; arguments: --rows 3
  - Case 3: expected 39; actual 39
  - Case 4: expected 148; actual 148; arguments: --rows 43
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 38, 6, 39, 148.
  - Case 1: expected 38; actual 38; arguments: --rows 10
  - Case 2: expected 6; actual 6; arguments: --rows 3
  - Case 3: expected 39; actual 39
  - Case 4: expected 148; actual 148; arguments: --rows 43

## Part 2 — Problem
Count safe tiles across 400000 rows.

### Proposed solution / implementation approach
Use integer bitsets and XOR shifted rows or rolling arrays.

Apply the same transition for 400,000 rows without storing the whole map. The Python solution shifts a bitset and XORs the shifts, then clips it to the original width. The JavaScript and C++ versions reuse two rows with permanent safe padding at each end.

### Expected outcome
An independent one-column case starts at ^ and is safe from the second row onward, giving 399999 safe tiles at the default row count.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 38, 6, 399999, 148.
  - Case 1: expected 38; actual 38; arguments: --rows 10
  - Case 2: expected 6; actual 6; arguments: --rows 3
  - Case 3: expected 399999; actual 399999
  - Case 4: expected 148; actual 148; arguments: --rows 43
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 38, 6, 399999, 148.
  - Case 1: expected 38; actual 38; arguments: --rows 10
  - Case 2: expected 6; actual 6; arguments: --rows 3
  - Case 3: expected 399999; actual 399999
  - Case 4: expected 148; actual 148; arguments: --rows 43
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 38, 6, 399999, 148.
  - Case 1: expected 38; actual 38; arguments: --rows 10
  - Case 2: expected 6; actual 6; arguments: --rows 3
  - Case 3: expected 399999; actual 399999
  - Case 4: expected 148; actual 148; arguments: --rows 43

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
