# 2018 · Day 14: Chocolate Charts

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/14

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Two elves use a shared scoreboard while developing new recipes. The digits they add change both the scoreboard and the recipes they select next.

## Part 1 — Problem
Find ten recipe scores after input count.

### Proposed solution / implementation approach
Append decimal digits of sum, update elf indices.

Start with scores 3 and 7. Append the sum as one or two decimal digits, then move both cursors using their current recipe scores and the new length. When enough scores exist, read the ten digits just after the requested count.

### Expected outcome
After recipe count 9, the next ten scores are 5158916779.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 5158916779, 0124515891, 9251071085, 5941429882, 3710101245.
  - Case 1: expected 5158916779; actual 5158916779
  - Case 2: expected 0124515891; actual 0124515891
  - Case 3: expected 9251071085; actual 9251071085
  - Case 4: expected 5941429882; actual 5941429882
  - Case 5: expected 3710101245; actual 3710101245
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 5158916779, 0124515891, 9251071085, 5941429882, 3710101245.
  - Case 1: expected 5158916779; actual 5158916779
  - Case 2: expected 0124515891; actual 0124515891
  - Case 3: expected 9251071085; actual 9251071085
  - Case 4: expected 5941429882; actual 5941429882
  - Case 5: expected 3710101245; actual 3710101245
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 5158916779, 0124515891, 9251071085, 5941429882, 3710101245.
  - Case 1: expected 5158916779; actual 5158916779
  - Case 2: expected 0124515891; actual 0124515891
  - Case 3: expected 9251071085; actual 9251071085
  - Case 4: expected 5941429882; actual 5941429882
  - Case 5: expected 3710101245; actual 3710101245

## Part 2 — Problem
Find first occurrence of input digit pattern.

### Proposed solution / implementation approach
Check suffix after each appended digit or use streaming KMP.

Keep the target as digit text so leading zeroes are meaningful. Match scores as they first appear, including the initial 3 and 7 and both digits of a two-digit sum. A KMP prefix table reuses overlapping matches and yields the first index without scanning the entire board again.

### Expected outcome
The pattern 01245 first starts at index 5; its leading zero is part of the target.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 9, 5, 18, 2018, 0, 1, 2, 2.
  - Case 1: expected 9; actual 9
  - Case 2: expected 5; actual 5
  - Case 3: expected 18; actual 18
  - Case 4: expected 2018; actual 2018
  - Case 5: expected 0; actual 0
  - Case 6: expected 1; actual 1
  - Case 7: expected 2; actual 2
  - Case 8: expected 2; actual 2
- JavaScript: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 9, 5, 18, 2018, 0, 1, 2, 2.
  - Case 1: expected 9; actual 9
  - Case 2: expected 5; actual 5
  - Case 3: expected 18; actual 18
  - Case 4: expected 2018; actual 2018
  - Case 5: expected 0; actual 0
  - Case 6: expected 1; actual 1
  - Case 7: expected 2; actual 2
  - Case 8: expected 2; actual 2
- C++: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 9, 5, 18, 2018, 0, 1, 2, 2.
  - Case 1: expected 9; actual 9
  - Case 2: expected 5; actual 5
  - Case 3: expected 18; actual 18
  - Case 4: expected 2018; actual 2018
  - Case 5: expected 0; actual 0
  - Case 6: expected 1; actual 1
  - Case 7: expected 2; actual 2
  - Case 8: expected 2; actual 2

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
