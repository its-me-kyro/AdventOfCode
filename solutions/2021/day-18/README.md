# 2021 · Day 18: Snailfish

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/18

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The submarine crew works through arithmetic expressed as nested pairs. Each addition follows reduction rules, and the resulting structure is scored by its magnitude.

## Part 1 — Problem
Find magnitude of sum of nested pair numbers.

### Proposed solution / implementation approach
Represent leaves with depth; add by increasing depth, repeatedly explode leftmost deep pair then split, reduce magnitude.

Store each regular number alongside its nesting depth. Joining two operands raises every depth by one. Repeatedly explode the leftmost eligible pair before allowing any split, then fold adjacent siblings with weights three and two to calculate magnitude.

### Expected outcome
The ten-number example produces magnitude 4140, also checked with an independent recursive tree reducer.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 4140, 143, 2918, 2911, 3120, 640, 140, 3456, 4398, 2643.
  - Case 1: expected 4140; actual 4140
  - Case 2: expected 143; actual 143
  - Case 3: expected 2918; actual 2918
  - Case 4: expected 2911; actual 2911
  - Case 5: expected 3120; actual 3120
  - Case 6: expected 640; actual 640
  - Case 7: expected 140; actual 140
  - Case 8: expected 3456; actual 3456
  - Case 9: expected 4398; actual 4398
  - Case 10: expected 2643; actual 2643
- JavaScript: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 4140, 143, 2918, 2911, 3120, 640, 140, 3456, 4398, 2643.
  - Case 1: expected 4140; actual 4140
  - Case 2: expected 143; actual 143
  - Case 3: expected 2918; actual 2918
  - Case 4: expected 2911; actual 2911
  - Case 5: expected 3120; actual 3120
  - Case 6: expected 640; actual 640
  - Case 7: expected 140; actual 140
  - Case 8: expected 3456; actual 3456
  - Case 9: expected 4398; actual 4398
  - Case 10: expected 2643; actual 2643
- C++: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 4140, 143, 2918, 2911, 3120, 640, 140, 3456, 4398, 2643.
  - Case 1: expected 4140; actual 4140
  - Case 2: expected 143; actual 143
  - Case 3: expected 2918; actual 2918
  - Case 4: expected 2911; actual 2911
  - Case 5: expected 3120; actual 3120
  - Case 6: expected 640; actual 640
  - Case 7: expected 140; actual 140
  - Case 8: expected 3456; actual 3456
  - Case 9: expected 4398; actual 4398
  - Case 10: expected 2643; actual 2643

## Part 2 — Problem
Find largest magnitude of any ordered distinct pair.

### Proposed solution / implementation approach
Try all ordered pairs with independent copies and reduction.

Try every ordered pair of distinct input positions and perform a fresh reduction each time. Order matters even when both operands are used, so evaluating only one order can miss the maximum.

### Expected outcome
The example’s maximum ordered-pair magnitude is 3993.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 3993, 197, 2840, 1777, 3120, 673, 150, 3710, 4323, 3310.
  - Case 1: expected 3993; actual 3993
  - Case 2: expected 197; actual 197
  - Case 3: expected 2840; actual 2840
  - Case 4: expected 1777; actual 1777
  - Case 5: expected 3120; actual 3120
  - Case 6: expected 673; actual 673
  - Case 7: expected 150; actual 150
  - Case 8: expected 3710; actual 3710
  - Case 9: expected 4323; actual 4323
  - Case 10: expected 3310; actual 3310
- JavaScript: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 3993, 197, 2840, 1777, 3120, 673, 150, 3710, 4323, 3310.
  - Case 1: expected 3993; actual 3993
  - Case 2: expected 197; actual 197
  - Case 3: expected 2840; actual 2840
  - Case 4: expected 1777; actual 1777
  - Case 5: expected 3120; actual 3120
  - Case 6: expected 673; actual 673
  - Case 7: expected 150; actual 150
  - Case 8: expected 3710; actual 3710
  - Case 9: expected 4323; actual 4323
  - Case 10: expected 3310; actual 3310
- C++: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 3993, 197, 2840, 1777, 3120, 673, 150, 3710, 4323, 3310.
  - Case 1: expected 3993; actual 3993
  - Case 2: expected 197; actual 197
  - Case 3: expected 2840; actual 2840
  - Case 4: expected 1777; actual 1777
  - Case 5: expected 3120; actual 3120
  - Case 6: expected 673; actual 673
  - Case 7: expected 150; actual 150
  - Case 8: expected 3710; actual 3710
  - Case 9: expected 4323; actual 4323
  - Case 10: expected 3310; actual 3310

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
