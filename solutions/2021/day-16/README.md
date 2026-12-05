# 2021 · Day 16: Packet Decoder

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/16

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A hexadecimal distress transmission hides a hierarchy of packets. Their headers supply a version inventory, and their payloads encode a calculation.

## Part 1 — Problem
Sum version numbers in binary packet tree.

### Proposed solution / implementation approach
Convert hex to bits, recursively parse literal/operator packets by declared length or count.

Expand each hex digit to four bits and walk them with a cursor. Literal packets consume groups until their final marker; operators use either a bit budget or a child count. Sum versions as the tree is parsed, including all descendants.

### Expected outcome
The nested transmission 8A004A801A8002F478 yields version total 16.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 6, 9, 14, 16, 12, 23, 31, 7, 20, 3.
  - Case 1: expected 6; actual 6
  - Case 2: expected 9; actual 9
  - Case 3: expected 14; actual 14
  - Case 4: expected 16; actual 16
  - Case 5: expected 12; actual 12
  - Case 6: expected 23; actual 23
  - Case 7: expected 31; actual 31
  - Case 8: expected 7; actual 7
  - Case 9: expected 20; actual 20
  - Case 10: expected 3; actual 3
- JavaScript: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 6, 9, 14, 16, 12, 23, 31, 7, 20, 3.
  - Case 1: expected 6; actual 6
  - Case 2: expected 9; actual 9
  - Case 3: expected 14; actual 14
  - Case 4: expected 16; actual 16
  - Case 5: expected 12; actual 12
  - Case 6: expected 23; actual 23
  - Case 7: expected 31; actual 31
  - Case 8: expected 7; actual 7
  - Case 9: expected 20; actual 20
  - Case 10: expected 3; actual 3
- C++: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 6, 9, 14, 16, 12, 23, 31, 7, 20, 3.
  - Case 1: expected 6; actual 6
  - Case 2: expected 9; actual 9
  - Case 3: expected 14; actual 14
  - Case 4: expected 16; actual 16
  - Case 5: expected 12; actual 12
  - Case 6: expected 23; actual 23
  - Case 7: expected 31; actual 31
  - Case 8: expected 7; actual 7
  - Case 9: expected 20; actual 20
  - Case 10: expected 3; actual 3

## Part 2 — Problem
Evaluate packet expression.

### Proposed solution / implementation approach
Evaluate parsed tree using type-specific arithmetic and comparisons.

Evaluate each child before applying its parent operator. Comparison operators use exactly two values. Enforce operator boundaries and permit only zero padding beyond the outer packet; use exact integer calculations and report values outside the C++ implementation’s range rather than silently overflowing.

### Expected outcome
The compact sum packet C200B40A82 evaluates to 3. The independent nested fixture also checks exact arithmetic above 2^53.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 2021, 3, 54, 7, 9, 1, 0, 0, 1, 18446744073709551615, 9007199254741013.
  - Case 1: expected 2021; actual 2021
  - Case 2: expected 3; actual 3
  - Case 3: expected 54; actual 54
  - Case 4: expected 7; actual 7
  - Case 5: expected 9; actual 9
  - Case 6: expected 1; actual 1
  - Case 7: expected 0; actual 0
  - Case 8: expected 0; actual 0
  - Case 9: expected 1; actual 1
  - Case 10: expected 18446744073709551615; actual 18446744073709551615
  - Case 11: expected 9007199254741013; actual 9007199254741013
- JavaScript: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 2021, 3, 54, 7, 9, 1, 0, 0, 1, 18446744073709551615, 9007199254741013.
  - Case 1: expected 2021; actual 2021
  - Case 2: expected 3; actual 3
  - Case 3: expected 54; actual 54
  - Case 4: expected 7; actual 7
  - Case 5: expected 9; actual 9
  - Case 6: expected 1; actual 1
  - Case 7: expected 0; actual 0
  - Case 8: expected 0; actual 0
  - Case 9: expected 1; actual 1
  - Case 10: expected 18446744073709551615; actual 18446744073709551615
  - Case 11: expected 9007199254741013; actual 9007199254741013
- C++: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 2021, 3, 54, 7, 9, 1, 0, 0, 1, 18446744073709551615, 9007199254741013.
  - Case 1: expected 2021; actual 2021
  - Case 2: expected 3; actual 3
  - Case 3: expected 54; actual 54
  - Case 4: expected 7; actual 7
  - Case 5: expected 9; actual 9
  - Case 6: expected 1; actual 1
  - Case 7: expected 0; actual 0
  - Case 8: expected 0; actual 0
  - Case 9: expected 1; actual 1
  - Case 10: expected 18446744073709551615; actual 18446744073709551615
  - Case 11: expected 9007199254741013; actual 9007199254741013

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
