# 2016 · Day 19: An Elephant Named Joseph

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/19

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A line of presents changes hands as players leave a circle. The winner depends on which neighbor is removed on each turn.

## Part 1 — Problem
Find survivor when removing next elf in circle.

### Proposed solution / implementation approach
Use Josephus formula 2(n-largest power of 2)+1.

This is the step-two Josephus problem with one-based positions. Let p be the greatest power of two no larger than n. For n = p + r, eliminate r positions to reach a circle of size p, and the eventual survivor is 2r + 1.

### Expected outcome
In the example circle of five, player 3 wins.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 1, 1, 3, 1, 3, 5, 5, 7, 23, 25, 45, 47, 73, 18446744073709551615.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
  - Case 3: expected 3; actual 3
  - Case 4: expected 1; actual 1
  - Case 5: expected 3; actual 3
  - Case 6: expected 5; actual 5
  - Case 7: expected 5; actual 5
  - Case 8: expected 7; actual 7
  - Case 9: expected 23; actual 23
  - Case 10: expected 25; actual 25
  - Case 11: expected 45; actual 45
  - Case 12: expected 47; actual 47
  - Case 13: expected 73; actual 73
  - Case 14: expected 18446744073709551615; actual 18446744073709551615
- JavaScript: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 1, 1, 3, 1, 3, 5, 5, 7, 23, 25, 45, 47, 73, 18446744073709551615.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
  - Case 3: expected 3; actual 3
  - Case 4: expected 1; actual 1
  - Case 5: expected 3; actual 3
  - Case 6: expected 5; actual 5
  - Case 7: expected 5; actual 5
  - Case 8: expected 7; actual 7
  - Case 9: expected 23; actual 23
  - Case 10: expected 25; actual 25
  - Case 11: expected 45; actual 45
  - Case 12: expected 47; actual 47
  - Case 13: expected 73; actual 73
  - Case 14: expected 18446744073709551615; actual 18446744073709551615
- C++: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 1, 1, 3, 1, 3, 5, 5, 7, 23, 25, 45, 47, 73, 18446744073709551615.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
  - Case 3: expected 3; actual 3
  - Case 4: expected 1; actual 1
  - Case 5: expected 3; actual 3
  - Case 6: expected 5; actual 5
  - Case 7: expected 5; actual 5
  - Case 8: expected 7; actual 7
  - Case 9: expected 23; actual 23
  - Case 10: expected 25; actual 25
  - Case 11: expected 45; actual 45
  - Case 12: expected 47; actual 47
  - Case 13: expected 73; actual 73
  - Case 14: expected 18446744073709551615; actual 18446744073709551615

## Part 2 — Problem
Remove elf opposite instead.

### Proposed solution / implementation approach
Use power-of-three piecewise formula or two deques.

Eliminating the opposite position yields stretches that begin at powers of three. Let p be the greatest such power no larger than n. At n = p the winner is p itself. As n grows, winners increase by one through n = 2p, then by two up to the next power of three. The piecewise return values are p, n − p, and 2n − 3p. A direct circular simulation checks the transitions.

### Expected outcome
Removing the opposite player instead gives player 2 for a circle of five, checked by circular simulation.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 1, 1, 2, 7, 9, 1, 9, 11, 27, 1, 27, 29, 19, 6289078614652622814.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
  - Case 3: expected 2; actual 2
  - Case 4: expected 7; actual 7
  - Case 5: expected 9; actual 9
  - Case 6: expected 1; actual 1
  - Case 7: expected 9; actual 9
  - Case 8: expected 11; actual 11
  - Case 9: expected 27; actual 27
  - Case 10: expected 1; actual 1
  - Case 11: expected 27; actual 27
  - Case 12: expected 29; actual 29
  - Case 13: expected 19; actual 19
  - Case 14: expected 6289078614652622814; actual 6289078614652622814
- JavaScript: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 1, 1, 2, 7, 9, 1, 9, 11, 27, 1, 27, 29, 19, 6289078614652622814.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
  - Case 3: expected 2; actual 2
  - Case 4: expected 7; actual 7
  - Case 5: expected 9; actual 9
  - Case 6: expected 1; actual 1
  - Case 7: expected 9; actual 9
  - Case 8: expected 11; actual 11
  - Case 9: expected 27; actual 27
  - Case 10: expected 1; actual 1
  - Case 11: expected 27; actual 27
  - Case 12: expected 29; actual 29
  - Case 13: expected 19; actual 19
  - Case 14: expected 6289078614652622814; actual 6289078614652622814
- C++: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 1, 1, 2, 7, 9, 1, 9, 11, 27, 1, 27, 29, 19, 6289078614652622814.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
  - Case 3: expected 2; actual 2
  - Case 4: expected 7; actual 7
  - Case 5: expected 9; actual 9
  - Case 6: expected 1; actual 1
  - Case 7: expected 9; actual 9
  - Case 8: expected 11; actual 11
  - Case 9: expected 27; actual 27
  - Case 10: expected 1; actual 1
  - Case 11: expected 27; actual 27
  - Case 12: expected 29; actual 29
  - Case 13: expected 19; actual 19
  - Case 14: expected 6289078614652622814; actual 6289078614652622814

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
