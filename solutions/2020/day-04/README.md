# 2020 · Day 04: Passport Processing

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/4

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Travel documents are stored as uneven blocks of key–value fields. A passport must first have the essential fields, and then its data must stand up to a closer inspection.

## Part 1 — Problem
Count passports containing required fields.

### Proposed solution / implementation approach
Split blank-line records and test required key subset.

Separate passport records at blank lines and read each key–value pair within its record. Require birth, issue, and expiry years, height, hair and eye colors, and passport ID. Country ID is optional.

### Expected outcome
Both passports in the custom two-record check contain all required fields. Result: 2.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2

## Part 2 — Problem
Validate field formats and ranges.

### Proposed solution / implementation approach
Apply exact year, height, hair, eye and ID predicates.

After checking field presence, enforce each field’s bounds or exact format. Years need four digits; height has unit-specific limits; hair color, eye color, and the nine-digit passport ID each have separate rules.

### Expected outcome
The second record has birth year 1900, outside the allowed range, so only one passes full validation. Result: 1.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
