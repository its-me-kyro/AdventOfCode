# 2024 · Day 08: Resonant Collinearity

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/8

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A city roof map contains several antenna frequencies. Pairs that transmit at the same frequency indicate where interference can create antinodes.

## Part 1 — Problem
Count antinodes from same-frequency antenna pairs.

### Proposed solution / implementation approach
For pair a,b add a-(b-a) and b+(b-a) within grid.

Group antennas by symbol. For each pair project the entire difference vector once beyond each antenna, and keep only the resulting points inside the map. A global set deduplicates points shared by pairs or frequencies.

### Expected outcome
On the one-row map A.A.. the full-pair projection puts 1 antinode inside the map.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 1, 1, 1, 20, 14, 12, 24, 12, 11, 7, 20, 18.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
  - Case 4: expected 20; actual 20
  - Case 5: expected 14; actual 14
  - Case 6: expected 12; actual 12
  - Case 7: expected 24; actual 24
  - Case 8: expected 12; actual 12
  - Case 9: expected 11; actual 11
  - Case 10: expected 7; actual 7
  - Case 11: expected 20; actual 20
  - Case 12: expected 18; actual 18
- JavaScript: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 1, 1, 1, 20, 14, 12, 24, 12, 11, 7, 20, 18.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
  - Case 4: expected 20; actual 20
  - Case 5: expected 14; actual 14
  - Case 6: expected 12; actual 12
  - Case 7: expected 24; actual 24
  - Case 8: expected 12; actual 12
  - Case 9: expected 11; actual 11
  - Case 10: expected 7; actual 7
  - Case 11: expected 20; actual 20
  - Case 12: expected 18; actual 18
- C++: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 1, 1, 1, 20, 14, 12, 24, 12, 11, 7, 20, 18.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
  - Case 4: expected 20; actual 20
  - Case 5: expected 14; actual 14
  - Case 6: expected 12; actual 12
  - Case 7: expected 24; actual 24
  - Case 8: expected 12; actual 12
  - Case 9: expected 11; actual 11
  - Case 10: expected 7; actual 7
  - Case 11: expected 20; actual 20
  - Case 12: expected 18; actual 18

## Part 2 — Problem
Count resonant antinodes along pair harmonics.

### Proposed solution / implementation approach
Reduce the pair difference by the gcd to obtain the integer line step. Visit in-bounds points in both directions, including antennas, and deduplicate.

For each same-frequency pair, divide the row and column displacement by the greatest common divisor of their absolute values, then walk the resulting integer line in both directions. That includes the antennas and intermediary collinear cells; an isolated antenna alone contributes no line.

### Expected outcome
The same pair defines the whole row, so all 5 grid positions count.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 5, 5, 22, 41, 40, 37, 41, 36, 37, 33, 40, 38.
  - Case 1: expected 5; actual 5
  - Case 2: expected 5; actual 5
  - Case 3: expected 22; actual 22
  - Case 4: expected 41; actual 41
  - Case 5: expected 40; actual 40
  - Case 6: expected 37; actual 37
  - Case 7: expected 41; actual 41
  - Case 8: expected 36; actual 36
  - Case 9: expected 37; actual 37
  - Case 10: expected 33; actual 33
  - Case 11: expected 40; actual 40
  - Case 12: expected 38; actual 38
- JavaScript: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 5, 5, 22, 41, 40, 37, 41, 36, 37, 33, 40, 38.
  - Case 1: expected 5; actual 5
  - Case 2: expected 5; actual 5
  - Case 3: expected 22; actual 22
  - Case 4: expected 41; actual 41
  - Case 5: expected 40; actual 40
  - Case 6: expected 37; actual 37
  - Case 7: expected 41; actual 41
  - Case 8: expected 36; actual 36
  - Case 9: expected 37; actual 37
  - Case 10: expected 33; actual 33
  - Case 11: expected 40; actual 40
  - Case 12: expected 38; actual 38
- C++: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 5, 5, 22, 41, 40, 37, 41, 36, 37, 33, 40, 38.
  - Case 1: expected 5; actual 5
  - Case 2: expected 5; actual 5
  - Case 3: expected 22; actual 22
  - Case 4: expected 41; actual 41
  - Case 5: expected 40; actual 40
  - Case 6: expected 37; actual 37
  - Case 7: expected 41; actual 41
  - Case 8: expected 36; actual 36
  - Case 9: expected 37; actual 37
  - Case 10: expected 33; actual 33
  - Case 11: expected 40; actual 40
  - Case 12: expected 38; actual 38

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
