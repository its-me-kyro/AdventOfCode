# 2016 · Day 21: Scrambled Letters and Hash

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/21

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A puzzle-machine scrambles a toy string using a list of reversible operations. One part creates a scrambled string and the other recovers its starting order.

## Part 1 — Problem
Scramble a password with listed operations.

### Proposed solution / implementation approach
Implement swap, rotate, reverse and move operations in order.

Parse each instruction into an operation and its operands. Apply swaps, wrapping rotations, inclusive reversals, and remove-then-insert moves in order. Compute the index-based rotation from the letter's position before rotating.

### Expected outcome
The public operation list transforms abcde into decab with --start abcde.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): decab, fbdecgha, efghabcd.
  - Case 1: expected decab; actual decab; arguments: --start abcde
  - Case 2: expected fbdecgha; actual fbdecgha
  - Case 3: expected efghabcd; actual efghabcd
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): decab, fbdecgha, efghabcd.
  - Case 1: expected decab; actual decab; arguments: --start abcde
  - Case 2: expected fbdecgha; actual fbdecgha
  - Case 3: expected efghabcd; actual efghabcd
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): decab, fbdecgha, efghabcd.
  - Case 1: expected decab; actual decab; arguments: --start abcde
  - Case 2: expected fbdecgha; actual fbdecgha
  - Case 3: expected efghabcd; actual efghabcd

## Part 2 — Problem
Recover original password from scrambled result.

### Proposed solution / implementation approach
Reverse instructions; invert each operation, enumerate rotations for position-based rotate.

Work backward through the instructions. Swaps and reversals undo themselves, ordinary rotations reverse direction, and moves exchange their endpoint indexes. For an index-based rotation, try each rotation and retain only predecessors that give the observed string when scrambled. This also handles shorter strings whose forward mapping may be ambiguous: the program reports zero or multiple complete preimages rather than guessing.

### Expected outcome
For the same operations on eight distinct letters, the target made from abdcehfg has that unique original, verified by enumerating the eight-letter permutations.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): abdcehfg, efghdabc, abcdefgh.
  - Case 1: expected abdcehfg; actual abdcehfg; arguments: --target cdebfgah
  - Case 2: expected efghdabc; actual efghdabc
  - Case 3: expected abcdefgh; actual abcdefgh; arguments: --target efghabcd
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): abdcehfg, efghdabc, abcdefgh.
  - Case 1: expected abdcehfg; actual abdcehfg; arguments: --target cdebfgah
  - Case 2: expected efghdabc; actual efghdabc
  - Case 3: expected abcdefgh; actual abcdefgh; arguments: --target efghabcd
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): abdcehfg, efghdabc, abcdefgh.
  - Case 1: expected abdcehfg; actual abdcehfg; arguments: --target cdebfgah
  - Case 2: expected efghdabc; actual efghdabc
  - Case 3: expected abcdefgh; actual abcdefgh; arguments: --target efghabcd

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
