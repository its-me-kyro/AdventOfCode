# 2016 · Day 06: Signals and Noise

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/6

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A noisy channel corrupts repeated copies of a message from Santa. Even if no individual row is reliable, comparing the same position across copies can recover the message.

## Part 1 — Problem
Recover most common letter in each column.

### Proposed solution / implementation approach
Transpose lines and count column frequencies.

Count every letter separately at each column. The strongest candidate in a column is the letter observed most often there. Concatenating those winners maintains the original character positions.

### Expected outcome
The public 16-row example decodes to easter.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): easter, aya.
  - Case 1: expected easter; actual easter
  - Case 2: expected aya; actual aya
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): easter, aya.
  - Case 1: expected easter; actual easter
  - Case 2: expected aya; actual aya
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): easter, aya.
  - Case 1: expected easter; actual easter
  - Case 2: expected aya; actual aya

## Part 2 — Problem
Recover least common letter per column.

### Proposed solution / implementation approach
Choose minimum positive frequency in each column.

Reuse the column counts, but choose the least frequent observed character in each column. Characters with a count of zero are not candidates. The implementations choose the first alphabetical letter if a custom input ties.

### Expected outcome
Applying the least-frequent rule to the same rows decodes to advent.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): advent, bxa.
  - Case 1: expected advent; actual advent
  - Case 2: expected bxa; actual bxa
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): advent, bxa.
  - Case 1: expected advent; actual advent
  - Case 2: expected bxa; actual bxa
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): advent, bxa.
  - Case 1: expected advent; actual advent
  - Case 2: expected bxa; actual bxa

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
