# 2017 · Day 16: Permutation Promenade

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/16

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Sixteen performers execute a list of dance moves. Track how the moves rearrange them, including the result of repeating the choreography a billion times.

## Part 1 — Problem
Dance once using spin, exchange and partner moves.

### Proposed solution / implementation approach
Represent arrangement as list and apply instructions.

A spin or exchange permutes positions independently of the current names. A partner move swaps names independently of position. Accumulate these two permutations in input order and apply each to the original line.

### Expected outcome
For five performers, s1,x3/4,pe/b produces baedc.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): baedc, pabcdefghijklmno.
  - Case 1: expected baedc; actual baedc; arguments: --size 5
  - Case 2: expected pabcdefghijklmno; actual pabcdefghijklmno
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): baedc, pabcdefghijklmno.
  - Case 1: expected baedc; actual baedc; arguments: --size 5
  - Case 2: expected pabcdefghijklmno; actual pabcdefghijklmno
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): baedc, pabcdefghijklmno.
  - Case 1: expected baedc; actual baedc; arguments: --size 5
  - Case 2: expected pabcdefghijklmno; actual pabcdefghijklmno

## Part 2 — Problem
Dance one billion times.

### Proposed solution / implementation approach
Detect arrangement cycle or exponentiate commuting position and label permutations.

The position and name permutations commute, so the same dance repeated N times is the N-th power of each permutation. Compose each permutation with itself to double its exponent, and apply the powers selected by the binary digits of N.

### Expected outcome
At a custom size of five and after two rounds, the same choreography produces ceadb.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): ceadb, abcde, abcdefghijklmnop, dfebac, abcdefghijklmnop.
  - Case 1: expected ceadb; actual ceadb; arguments: --size 5 --rounds 2
  - Case 2: expected abcde; actual abcde; arguments: --size 5
  - Case 3: expected abcdefghijklmnop; actual abcdefghijklmnop; arguments: --rounds 0
  - Case 4: expected dfebac; actual dfebac; arguments: --size 6 --rounds 47
  - Case 5: expected abcdefghijklmnop; actual abcdefghijklmnop
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): ceadb, abcde, abcdefghijklmnop, dfebac, abcdefghijklmnop.
  - Case 1: expected ceadb; actual ceadb; arguments: --size 5 --rounds 2
  - Case 2: expected abcde; actual abcde; arguments: --size 5
  - Case 3: expected abcdefghijklmnop; actual abcdefghijklmnop; arguments: --rounds 0
  - Case 4: expected dfebac; actual dfebac; arguments: --size 6 --rounds 47
  - Case 5: expected abcdefghijklmnop; actual abcdefghijklmnop
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): ceadb, abcde, abcdefghijklmnop, dfebac, abcdefghijklmnop.
  - Case 1: expected ceadb; actual ceadb; arguments: --size 5 --rounds 2
  - Case 2: expected abcde; actual abcde; arguments: --size 5
  - Case 3: expected abcdefghijklmnop; actual abcdefghijklmnop; arguments: --rounds 0
  - Case 4: expected dfebac; actual dfebac; arguments: --size 6 --rounds 47
  - Case 5: expected abcdefghijklmnop; actual abcdefghijklmnop

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
