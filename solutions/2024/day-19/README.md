# 2024 · Day 19: Linen Layout

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/19

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The hot-springs staff have a supply of patterned towels. They ask which longer stripe designs can be assembled and how many arrangements each design allows.

## Part 1 — Problem
Count designs constructible from available towels.

### Proposed solution / implementation approach
DP over suffix positions matching towel prefixes.

Put the available towel patterns into a prefix trie. Starting at every reachable position of a design, walk its characters through the trie; each terminal node reaches a possible next position. The design is possible if its final position is reachable.

### Expected outcome
The sample set contains 6 constructible designs.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 6, 4, 2, 4, 4, 6, 1, 5, 1.
  - Case 1: expected 6; actual 6
  - Case 2: expected 4; actual 4
  - Case 3: expected 2; actual 2
  - Case 4: expected 4; actual 4
  - Case 5: expected 4; actual 4
  - Case 6: expected 6; actual 6
  - Case 7: expected 1; actual 1
  - Case 8: expected 5; actual 5
  - Case 9: expected 1; actual 1
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 6, 4, 2, 4, 4, 6, 1, 5, 1.
  - Case 1: expected 6; actual 6
  - Case 2: expected 4; actual 4
  - Case 3: expected 2; actual 2
  - Case 4: expected 4; actual 4
  - Case 5: expected 4; actual 4
  - Case 6: expected 6; actual 6
  - Case 7: expected 1; actual 1
  - Case 8: expected 5; actual 5
  - Case 9: expected 1; actual 1
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 6, 4, 2, 4, 4, 6, 1, 5, 1.
  - Case 1: expected 6; actual 6
  - Case 2: expected 4; actual 4
  - Case 3: expected 2; actual 2
  - Case 4: expected 4; actual 4
  - Case 5: expected 4; actual 4
  - Case 6: expected 6; actual 6
  - Case 7: expected 1; actual 1
  - Case 8: expected 5; actual 5
  - Case 9: expected 1; actual 1

## Part 2 — Problem
Count all possible constructions.

### Proposed solution / implementation approach
Sum DP counts for each matching prefix rather than Boolean reachability.

Instead of a yes/no flag, store the exact number of ways to reach every position and forward that count each time a towel pattern ends. The increasing position order ensures every prefix arrangement contributes exactly once. Counts can grow beyond both fixed-width integers and JavaScript’s safe integer range.

### Expected outcome
The same designs have 16 constructions total. A 140-stripe design with one- and two-stripe towels also tests an exact count beyond 64 bits.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 16, 13, 2, 4, 5, 20, 3, 6, 131151201344081895336534324866.
  - Case 1: expected 16; actual 16
  - Case 2: expected 13; actual 13
  - Case 3: expected 2; actual 2
  - Case 4: expected 4; actual 4
  - Case 5: expected 5; actual 5
  - Case 6: expected 20; actual 20
  - Case 7: expected 3; actual 3
  - Case 8: expected 6; actual 6
  - Case 9: expected 131151201344081895336534324866; actual 131151201344081895336534324866
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 16, 13, 2, 4, 5, 20, 3, 6, 131151201344081895336534324866.
  - Case 1: expected 16; actual 16
  - Case 2: expected 13; actual 13
  - Case 3: expected 2; actual 2
  - Case 4: expected 4; actual 4
  - Case 5: expected 5; actual 5
  - Case 6: expected 20; actual 20
  - Case 7: expected 3; actual 3
  - Case 8: expected 6; actual 6
  - Case 9: expected 131151201344081895336534324866; actual 131151201344081895336534324866
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 16, 13, 2, 4, 5, 20, 3, 6, 131151201344081895336534324866.
  - Case 1: expected 16; actual 16
  - Case 2: expected 13; actual 13
  - Case 3: expected 2; actual 2
  - Case 4: expected 4; actual 4
  - Case 5: expected 5; actual 5
  - Case 6: expected 20; actual 20
  - Case 7: expected 3; actual 3
  - Case 8: expected 6; actual 6
  - Case 9: expected 131151201344081895336534324866; actual 131151201344081895336534324866

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
