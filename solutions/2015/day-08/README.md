# 2015 · Day 08: Matchsticks

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/8

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Santa is moving his list into digital storage. A quoted line takes up a different number of characters on the page than it does after the computer reads it.

## Part 1 — Problem
Compare literal length with decoded string length.

### Proposed solution / implementation approach
Scan escapes for quotes, backslashes and hex bytes; subtract decoded length.

Walk each literal between its outside quotes. A regular character takes one source character; an escaped quote or backslash takes two; a hexadecimal escape takes four. Each contributes one decoded character. Subtract the decoded length from the source length, including the original outside quotes, and add the differences for every line.

### Expected outcome
For the four published literals, the total source length is 23 and the decoded length is 11 → difference 12.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 12, 13.
  - Case 1: expected 12; actual 12
  - Case 2: expected 13; actual 13
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 12, 13.
  - Case 1: expected 12; actual 12
  - Case 2: expected 13; actual 13
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 12, 13.
  - Case 1: expected 12; actual 12
  - Case 2: expected 13; actual 13

## Part 2 — Problem
Compare re-encoded and original lengths.

### Proposed solution / implementation approach
Count escaped quotes/backslashes plus two enclosing quotes per line.

Calculate the size of a new literal that would hold the entire old source line as text. The new enclosing quotes add two characters, and every quote or backslash in the old line needs one extra backslash. That overhead is the difference between the new and old lengths, so you can sum it without constructing the encoded strings.

### Expected outcome
Encoding those same four source lines adds 19 characters in total.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 19, 16.
  - Case 1: expected 19; actual 19
  - Case 2: expected 16; actual 16
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 19, 16.
  - Case 1: expected 19; actual 19
  - Case 2: expected 16; actual 16
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 19, 16.
  - Case 1: expected 19; actual 19
  - Case 2: expected 16; actual 16

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
