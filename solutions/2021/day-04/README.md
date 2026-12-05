# 2021 · Day 04: Giant Squid

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/4

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A giant squid joins the submarine during the dive. A round of bingo turns a stream of drawn numbers and several boards into a contest over which board wins when.

## Part 1 — Problem
Find score of first winning bingo board.

### Proposed solution / implementation approach
Mark called numbers, detect complete rows/columns, multiply unmarked sum by call.

Apply each draw to every unfinished board. The implementation records marks as a 25-bit mask and compares it to ten fixed row or column masks. As soon as a board is complete, multiply the current number by the sum of its unmarked entries. Diagonals do not count.

### Expected outcome
In the three-board example, the first winner leaves an unmarked sum of 188 on draw 24, which gives 4512.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 4512, 1550, 31300.
  - Case 1: expected 4512; actual 4512
  - Case 2: expected 1550; actual 1550
  - Case 3: expected 31300; actual 31300
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 4512, 1550, 31300.
  - Case 1: expected 4512; actual 4512
  - Case 2: expected 1550; actual 1550
  - Case 3: expected 31300; actual 31300
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 4512, 1550, 31300.
  - Case 1: expected 4512; actual 4512
  - Case 2: expected 1550; actual 1550
  - Case 3: expected 31300; actual 31300

## Part 2 — Problem
Find last winning board.

### Proposed solution / implementation approach
Remove winners from active set until final winner.

Keep a separate set of already finished boards so that a winner is scored only on its first winning draw. Continue until every board has completed, then return the last winner’s score. For a custom simultaneous finish, the implementation treats the earlier input board as first and the later input board as last.

### Expected outcome
The last board in that example leaves 148 unmarked on draw 13, which gives 1924.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1924, 11050, 23010.
  - Case 1: expected 1924; actual 1924
  - Case 2: expected 11050; actual 11050
  - Case 3: expected 23010; actual 23010
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1924, 11050, 23010.
  - Case 1: expected 1924; actual 1924
  - Case 2: expected 11050; actual 11050
  - Case 3: expected 23010; actual 23010
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1924, 11050, 23010.
  - Case 1: expected 1924; actual 1924
  - Case 2: expected 11050; actual 11050
  - Case 3: expected 23010; actual 23010

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
