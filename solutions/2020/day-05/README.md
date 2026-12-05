# 2020 · Day 05: Binary Boarding

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/5

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A boarding pass encodes a seat by repeatedly splitting the available rows and columns. The traveler needs both the highest scanned seat ID and their own missing seat.

## Part 1 — Problem
Find maximum seat ID.

### Proposed solution / implementation approach
Translate F/L to zero and B/R to one, parse binary.

Interpret F and L as zero, and B and R as one. The first seven bits determine the row and the final three the column. Reading all ten bits as a single binary number gives the same value as row times eight plus column. Take the largest ID.

### Expected outcome
The three sample boarding passes decode to IDs 567, 119, and 820. The highest ID is 820.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 820.
  - Case 1: expected 820; actual 820
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 820.
  - Case 1: expected 820; actual 820
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 820.
  - Case 1: expected 820; actual 820

## Part 2 — Problem
Find missing seat with neighbors present.

### Proposed solution / implementation approach
Sort IDs and find gap of two.

Sort the decoded IDs and inspect successive values. A gap of exactly two identifies a missing ID that has both immediate neighbors, excluding the unused seats outside the occupied range.

### Expected outcome
A custom set of passes encodes 100, 101, 103, and 104, so the missing seat with both neighbors is 102.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 102.
  - Case 1: expected 102; actual 102
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 102.
  - Case 1: expected 102; actual 102
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 102.
  - Case 1: expected 102; actual 102

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
