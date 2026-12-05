# 2020 · Day 16: Ticket Translation

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/16

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
You have a ticket with unlabeled fields and a set of rules defining which values each field can hold. Nearby tickets provide clues, but some contain invalid values.

## Part 1 — Problem
Sum invalid values in nearby tickets.

### Proposed solution / implementation approach
Parse ranges and reject numbers matching no field.

Check every value on nearby tickets against all allowed ranges. An invalid value is one accepted by no rule at all. Sum those values, including multiple invalid values from a single ticket if present.

### Expected outcome
The three-field scanning fixture's invalid values are 4, 55, and 12, which sum to 71.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 71.
  - Case 1: expected 71; actual 71
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 71.
  - Case 1: expected 71; actual 71
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 71.
  - Case 1: expected 71; actual 71

## Part 2 — Problem
Find product of departure fields on own ticket.

### Proposed solution / implementation approach
Filter valid tickets; intersect column candidates and solve bipartite assignment.

Discard tickets containing any invalid value. For each column, keep only field names whose rules accept every value in that column. Find a one-to-one assignment across the columns, then multiply values from your own ticket in fields whose names start with departure.

### Expected outcome
The custom three-field assignment identifies departure row as the column containing 11 on your ticket.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 11.
  - Case 1: expected 11; actual 11
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 11.
  - Case 1: expected 11; actual 11
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 11.
  - Case 1: expected 11; actual 11

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
