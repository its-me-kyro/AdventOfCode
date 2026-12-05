# 2020 · Day 14: Docking Data

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/14

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A ferry computer uses bit masks while writing data to memory. The first decoder applies a mask to the value; the second uses it to select the destination addresses.

## Part 1 — Problem
Sum memory after applying mask to values.

### Proposed solution / implementation approach
Precompute AND/OR masks, write each masked value to address.

Convert the mask into two bit sets: one clears the positions marked 0, and the other sets the positions marked 1. Apply both to each incoming value before overwriting that address. Sum the final contents, not the intermediate writes.

### Expected outcome
The fixture with three writes and a mask forcing bit 6 on and bit 1 off leaves a memory sum of 165.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 165.
  - Case 1: expected 165; actual 165
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 165.
  - Case 1: expected 165; actual 165
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 165.
  - Case 1: expected 165; actual 165

## Part 2 — Problem
Apply floating mask to addresses.

### Proposed solution / implementation approach
Expand floating bits into addresses; overwrite values and sum final memory.

Set the address bits marked 1, leave bits marked 0 as they were, and generate both choices for every floating position. Write the unmodified value to all resulting addresses. Later writes replace any earlier contents at the same addresses.

### Expected outcome
The two-mask floating-address fixture leaves a sum of 208 after overlaps are overwritten.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 208.
  - Case 1: expected 208; actual 208
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 208.
  - Case 1: expected 208; actual 208
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 208.
  - Case 1: expected 208; actual 208

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
