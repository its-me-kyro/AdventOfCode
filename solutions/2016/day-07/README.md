# 2016 · Day 07: Internet Protocol Version 7

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/7

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
In a fictional network, the strings representing addresses contain ordinary sections and bracketed sections. Short patterns help decide which pretend capabilities each address supports.

## Part 1 — Problem
Count addresses with TLS support.

### Proposed solution / implementation approach
Split bracketed and unbracketed segments; require ABBA outside and none inside.

Split on brackets and examine four-character windows inside each resulting segment. An ABBA has equal first and last symbols, equal middle symbols, and a different outer symbol from the middle one. An address counts if an outside segment contains that pattern and no inside segment does. Checking segments separately prevents false matches spanning a bracket.

### Expected outcome
Two of the four official example addresses satisfy the ABBA rules.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 1.
  - Case 1: expected 2; actual 2
  - Case 2: expected 1; actual 1
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 1.
  - Case 1: expected 2; actual 2
  - Case 2: expected 1; actual 1
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 1.
  - Case 1: expected 2; actual 2
  - Case 2: expected 1; actual 1

## Part 2 — Problem
Count SSL support.

### Proposed solution / implementation approach
Collect outside ABA pairs and check corresponding BAB inside.

In each outside segment, collect three-character windows shaped ABA with distinct A and B. An inside segment must contain the corresponding BAB. Use pairs of letters to represent both kinds of patterns, reverse the in-bracket pairs, and test for an overlap.

### Expected outcome
Three of the four ABA/BAB example addresses satisfy the second rule.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 1.
  - Case 1: expected 3; actual 3
  - Case 2: expected 1; actual 1
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 1.
  - Case 1: expected 3; actual 3
  - Case 2: expected 1; actual 1
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 1.
  - Case 1: expected 3; actual 3
  - Case 2: expected 1; actual 1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
