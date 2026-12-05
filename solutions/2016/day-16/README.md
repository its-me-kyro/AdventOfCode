# 2016 · Day 16: Dragon Checksum

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/16

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A damaged disk needs a repeatable stream of binary data and a checksum. A compact initial pattern expands to fit each requested disk.

## Part 1 — Problem
Generate disk data and checksum for size 272.

### Proposed solution / implementation approach
Expand with reverse complemented suffix; trim and reduce equal bit pairs until odd length.

Each expansion consists of the old word, a zero, and its reversed bitwise complement. Represent only the expansion lengths. A prefix-parity request that lands in the mirrored tail maps to an earlier prefix and one parity correction for the complemented bits. The checksum reductions partition the disk into equal power-of-two blocks; compute each block parity by XORing adjacent prefix parities.

### Expected outcome
Official seed 10000 with --size 20 yields 01100.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 01100, 101001001011010, 0011001001000, 1, 11010011110011010.
  - Case 1: expected 01100; actual 01100; arguments: --size 20
  - Case 2: expected 101001001011010; actual 101001001011010; arguments: --size 15
  - Case 3: expected 0011001001000; actual 0011001001000; arguments: --size 26
  - Case 4: expected 1; actual 1; arguments: --size 1
  - Case 5: expected 11010011110011010; actual 11010011110011010
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 01100, 101001001011010, 0011001001000, 1, 11010011110011010.
  - Case 1: expected 01100; actual 01100; arguments: --size 20
  - Case 2: expected 101001001011010; actual 101001001011010; arguments: --size 15
  - Case 3: expected 0011001001000; actual 0011001001000; arguments: --size 26
  - Case 4: expected 1; actual 1; arguments: --size 1
  - Case 5: expected 11010011110011010; actual 11010011110011010
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 01100, 101001001011010, 0011001001000, 1, 11010011110011010.
  - Case 1: expected 01100; actual 01100; arguments: --size 20
  - Case 2: expected 101001001011010; actual 101001001011010; arguments: --size 15
  - Case 3: expected 0011001001000; actual 0011001001000; arguments: --size 26
  - Case 4: expected 1; actual 1; arguments: --size 1
  - Case 5: expected 11010011110011010; actual 11010011110011010

## Part 2 — Problem
Use size 35651584.

### Proposed solution / implementation approach
Use bytearrays or parity over power-of-two blocks to reduce memory.

Use the same method at the 35,651,584-bit disk size. Because the expansion remains virtual, storage grows with the seed and the number of expansions rather than with the disk. For each checksum block of size at least two, even parity yields 1 and odd parity yields 0; a one-bit block is unchanged.

### Expected outcome
Independent explicit expansion of seed 10000 to the real default size 35651584 yields 10111110011110111.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 01100, 101001001011010, 0011001001000, 1, 10111110011110111.
  - Case 1: expected 01100; actual 01100; arguments: --size 20
  - Case 2: expected 101001001011010; actual 101001001011010; arguments: --size 15
  - Case 3: expected 0011001001000; actual 0011001001000; arguments: --size 26
  - Case 4: expected 1; actual 1; arguments: --size 1
  - Case 5: expected 10111110011110111; actual 10111110011110111
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 01100, 101001001011010, 0011001001000, 1, 10111110011110111.
  - Case 1: expected 01100; actual 01100; arguments: --size 20
  - Case 2: expected 101001001011010; actual 101001001011010; arguments: --size 15
  - Case 3: expected 0011001001000; actual 0011001001000; arguments: --size 26
  - Case 4: expected 1; actual 1; arguments: --size 1
  - Case 5: expected 10111110011110111; actual 10111110011110111
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 01100, 101001001011010, 0011001001000, 1, 10111110011110111.
  - Case 1: expected 01100; actual 01100; arguments: --size 20
  - Case 2: expected 101001001011010; actual 101001001011010; arguments: --size 15
  - Case 3: expected 0011001001000; actual 0011001001000; arguments: --size 26
  - Case 4: expected 1; actual 1; arguments: --size 1
  - Case 5: expected 10111110011110111; actual 10111110011110111

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
