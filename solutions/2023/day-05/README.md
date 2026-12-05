# 2023 · Day 05: If You Give A Seed A Fertilizer

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/5

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A gardener uses an almanac to convert seed identifiers through several categories before reaching planting locations. Later, the seed list represents entire ranges.

## Part 1 — Problem
Find minimum location from individual seeds.

### Proposed solution / implementation approach
Apply first matching range translation per map stage, identity otherwise.

At each stage, look for the source interval containing the current identifier. Apply the offset from source start to destination start, or leave the identifier unchanged when no rule covers it. Find the least final location.

### Expected outcome
Four individual seeds in the seven-stage example reach a minimum location of 35.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 35, 5, 6, 7, 17, 7, 7, 7, 13.
  - Case 1: expected 35; actual 35
  - Case 2: expected 5; actual 5
  - Case 3: expected 6; actual 6
  - Case 4: expected 7; actual 7
  - Case 5: expected 17; actual 17
  - Case 6: expected 7; actual 7
  - Case 7: expected 7; actual 7
  - Case 8: expected 7; actual 7
  - Case 9: expected 13; actual 13
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 35, 5, 6, 7, 17, 7, 7, 7, 13.
  - Case 1: expected 35; actual 35
  - Case 2: expected 5; actual 5
  - Case 3: expected 6; actual 6
  - Case 4: expected 7; actual 7
  - Case 5: expected 17; actual 17
  - Case 6: expected 7; actual 7
  - Case 7: expected 7; actual 7
  - Case 8: expected 7; actual 7
  - Case 9: expected 13; actual 13
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 35, 5, 6, 7, 17, 7, 7, 7, 13.
  - Case 1: expected 35; actual 35
  - Case 2: expected 5; actual 5
  - Case 3: expected 6; actual 6
  - Case 4: expected 7; actual 7
  - Case 5: expected 17; actual 17
  - Case 6: expected 7; actual 7
  - Case 7: expected 7; actual 7
  - Case 8: expected 7; actual 7
  - Case 9: expected 13; actual 13

## Part 2 — Problem
Use seed intervals.

### Proposed solution / implementation approach
Split intervals at mapping boundaries, translate intersections and carry gaps unchanged.

Represent seed sets as half-open intervals. For one stage, split each pending interval into its overlap with a rule and any outside fragments. Translate the overlap once, keep fragments pending, and carry the final unmatched fragments forward unchanged. Merge touching or overlapping output intervals before the next stage.

### Expected outcome
Interpreting the same seed line as two start-and-length pairs yields a minimum of 46.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 46, 1, 23, 13, 17, 25, 7, 7, 13.
  - Case 1: expected 46; actual 46
  - Case 2: expected 1; actual 1
  - Case 3: expected 23; actual 23
  - Case 4: expected 13; actual 13
  - Case 5: expected 17; actual 17
  - Case 6: expected 25; actual 25
  - Case 7: expected 7; actual 7
  - Case 8: expected 7; actual 7
  - Case 9: expected 13; actual 13
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 46, 1, 23, 13, 17, 25, 7, 7, 13.
  - Case 1: expected 46; actual 46
  - Case 2: expected 1; actual 1
  - Case 3: expected 23; actual 23
  - Case 4: expected 13; actual 13
  - Case 5: expected 17; actual 17
  - Case 6: expected 25; actual 25
  - Case 7: expected 7; actual 7
  - Case 8: expected 7; actual 7
  - Case 9: expected 13; actual 13
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 46, 1, 23, 13, 17, 25, 7, 7, 13.
  - Case 1: expected 46; actual 46
  - Case 2: expected 1; actual 1
  - Case 3: expected 23; actual 23
  - Case 4: expected 13; actual 13
  - Case 5: expected 17; actual 17
  - Case 6: expected 25; actual 25
  - Case 7: expected 7; actual 7
  - Case 8: expected 7; actual 7
  - Case 9: expected 13; actual 13

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
