# 2015 · Day 02: I Was Told There Would Be No Math

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/2

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The elves need to order enough paper and ribbon to wrap rectangular presents.

## Original note from uploaded project
Each present is a box. Sum wrapping paper with slack, then ribbon plus a bow.

## Part 1 — Problem
Calculate wrapping paper for boxes.

### Proposed solution / implementation approach
Sum 2(lw+wh+hl) plus smallest face area.

Calculate the three face areas. Double their sum for the surface, then add the least face area as slack. Sum over boxes.

### Expected outcome
Example: a 2×3×4 box needs 58 square feet of paper.

### Source code
- [Python](part-1/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 101.
  - Case 1: expected 101; actual 101
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 101.
  - Case 1: expected 101; actual 101
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 101.
  - Case 1: expected 101; actual 101

## Part 2 — Problem
Calculate ribbon and bow lengths.

### Proposed solution / implementation approach
Sort dimensions; add twice the two smallest plus volume.

Sort each box’s dimensions. The shortest wrap uses twice the sum of the two smallest sides; add the product of all three for the bow.

### Expected outcome
The same box needs 34 feet of ribbon.

### Source code
- [Python](part-2/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 48.
  - Case 1: expected 48; actual 48
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 48.
  - Case 1: expected 48; actual 48
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 48.
  - Case 1: expected 48; actual 48

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
