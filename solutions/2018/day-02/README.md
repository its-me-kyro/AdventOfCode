# 2018 · Day 02: Inventory Management System

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/2

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
You check inventory labels for repeated letters, then look for the two box labels that differ at a single position.

## Part 1 — Problem
Compute checksum of box IDs.

### Proposed solution / implementation approach
Count IDs containing a letter exactly twice and exactly thrice; multiply totals.

Count letters per ID. An ID can contribute once to the double-letter total and once to the triple-letter total. Multiply those totals.

### Expected outcome
The seven-label checksum fixture returns 12.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 12.
  - Case 1: expected 12; actual 12
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 12.
  - Case 1: expected 12; actual 12
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 12.
  - Case 1: expected 12; actual 12

## Part 2 — Problem
Find common letters of IDs differing at one position.

### Proposed solution / implementation approach
Index strings with one position removed, or compare Hamming distance one.

Compare equal-length IDs and count differing character positions. The pair with one difference yields the common letters in their original order.

### Expected outcome
The matching-pair example shares the letters fgij.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): fgij.
  - Case 1: expected fgij; actual fgij
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): fgij.
  - Case 1: expected fgij; actual fgij
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): fgij.
  - Case 1: expected fgij; actual fgij

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
