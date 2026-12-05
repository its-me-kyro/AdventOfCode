# 2024 · Day 09: Disk Fragmenter

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/9

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A compact disk map alternates file lengths with gaps. The first compaction moves individual blocks, while the second keeps every moved file whole.

## Part 1 — Problem
Find checksum after moving individual blocks left.

### Proposed solution / implementation approach
Expand disk runs, two pointers swap rightmost file block into leftmost gap.

Expand the short digit map into indexed file blocks and empty cells. Swap the rightmost occupied block into the leftmost empty position until the two pointers meet. Sum position times file ID over occupied positions.

### Expected outcome
The published numeric example produces checksum 1928 after block compaction.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 25 reproducible sample/custom case(s) passed; expected output(s): 1928, 20, 351, 0, 190, 5, 1016, 9109, 0, 800, 3255, 70, 9, 8415, 6404, 0, 14104, 423, 9396, 9160, 1697, 3992, 159, 2328, 472.
  - Case 1: expected 1928; actual 1928
  - Case 2: expected 20; actual 20
  - Case 3: expected 351; actual 351
  - Case 4: expected 0; actual 0
  - Case 5: expected 190; actual 190
  - Case 6: expected 5; actual 5
  - Case 7: expected 1016; actual 1016
  - Case 8: expected 9109; actual 9109
  - Case 9: expected 0; actual 0
  - Case 10: expected 800; actual 800
  - Case 11: expected 3255; actual 3255
  - Case 12: expected 70; actual 70
  - Case 13: expected 9; actual 9
  - Case 14: expected 8415; actual 8415
  - Case 15: expected 6404; actual 6404
  - Case 16: expected 0; actual 0
  - Case 17: expected 14104; actual 14104
  - Case 18: expected 423; actual 423
  - Case 19: expected 9396; actual 9396
  - Case 20: expected 9160; actual 9160
  - Case 21: expected 1697; actual 1697
  - Case 22: expected 3992; actual 3992
  - Case 23: expected 159; actual 159
  - Case 24: expected 2328; actual 2328
  - Case 25: expected 472; actual 472
- JavaScript: sample-tested — 25 reproducible sample/custom case(s) passed; expected output(s): 1928, 20, 351, 0, 190, 5, 1016, 9109, 0, 800, 3255, 70, 9, 8415, 6404, 0, 14104, 423, 9396, 9160, 1697, 3992, 159, 2328, 472.
  - Case 1: expected 1928; actual 1928
  - Case 2: expected 20; actual 20
  - Case 3: expected 351; actual 351
  - Case 4: expected 0; actual 0
  - Case 5: expected 190; actual 190
  - Case 6: expected 5; actual 5
  - Case 7: expected 1016; actual 1016
  - Case 8: expected 9109; actual 9109
  - Case 9: expected 0; actual 0
  - Case 10: expected 800; actual 800
  - Case 11: expected 3255; actual 3255
  - Case 12: expected 70; actual 70
  - Case 13: expected 9; actual 9
  - Case 14: expected 8415; actual 8415
  - Case 15: expected 6404; actual 6404
  - Case 16: expected 0; actual 0
  - Case 17: expected 14104; actual 14104
  - Case 18: expected 423; actual 423
  - Case 19: expected 9396; actual 9396
  - Case 20: expected 9160; actual 9160
  - Case 21: expected 1697; actual 1697
  - Case 22: expected 3992; actual 3992
  - Case 23: expected 159; actual 159
  - Case 24: expected 2328; actual 2328
  - Case 25: expected 472; actual 472
- C++: sample-tested — 25 reproducible sample/custom case(s) passed; expected output(s): 1928, 20, 351, 0, 190, 5, 1016, 9109, 0, 800, 3255, 70, 9, 8415, 6404, 0, 14104, 423, 9396, 9160, 1697, 3992, 159, 2328, 472.
  - Case 1: expected 1928; actual 1928
  - Case 2: expected 20; actual 20
  - Case 3: expected 351; actual 351
  - Case 4: expected 0; actual 0
  - Case 5: expected 190; actual 190
  - Case 6: expected 5; actual 5
  - Case 7: expected 1016; actual 1016
  - Case 8: expected 9109; actual 9109
  - Case 9: expected 0; actual 0
  - Case 10: expected 800; actual 800
  - Case 11: expected 3255; actual 3255
  - Case 12: expected 70; actual 70
  - Case 13: expected 9; actual 9
  - Case 14: expected 8415; actual 8415
  - Case 15: expected 6404; actual 6404
  - Case 16: expected 0; actual 0
  - Case 17: expected 14104; actual 14104
  - Case 18: expected 423; actual 423
  - Case 19: expected 9396; actual 9396
  - Case 20: expected 9160; actual 9160
  - Case 21: expected 1697; actual 1697
  - Case 22: expected 3992; actual 3992
  - Case 23: expected 159; actual 159
  - Case 24: expected 2328; actual 2328
  - Case 25: expected 472; actual 472

## Part 2 — Problem
Move whole files in descending ID order.

### Proposed solution / implementation approach
Track file and free spans, move to earliest fitting earlier gap, update intervals.

Store file spans and contiguous free spans; merge adjacent free spans even when a zero-length file separates their encoded runs. Visit files in descending ID and use a minimum-start heap for each possible file length. Only earlier free spans are eligible; a newly freed original location is to the right of every file still to process.

### Expected outcome
The same numeric example produces checksum 2858 when each moved file stays whole.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 25 reproducible sample/custom case(s) passed; expected output(s): 2858, 20, 373, 0, 247, 5, 1304, 12482, 0, 860, 3523, 85, 9, 10068, 10324, 0, 15839, 447, 12760, 17403, 1995, 5146, 159, 3077, 960.
  - Case 1: expected 2858; actual 2858
  - Case 2: expected 20; actual 20
  - Case 3: expected 373; actual 373
  - Case 4: expected 0; actual 0
  - Case 5: expected 247; actual 247
  - Case 6: expected 5; actual 5
  - Case 7: expected 1304; actual 1304
  - Case 8: expected 12482; actual 12482
  - Case 9: expected 0; actual 0
  - Case 10: expected 860; actual 860
  - Case 11: expected 3523; actual 3523
  - Case 12: expected 85; actual 85
  - Case 13: expected 9; actual 9
  - Case 14: expected 10068; actual 10068
  - Case 15: expected 10324; actual 10324
  - Case 16: expected 0; actual 0
  - Case 17: expected 15839; actual 15839
  - Case 18: expected 447; actual 447
  - Case 19: expected 12760; actual 12760
  - Case 20: expected 17403; actual 17403
  - Case 21: expected 1995; actual 1995
  - Case 22: expected 5146; actual 5146
  - Case 23: expected 159; actual 159
  - Case 24: expected 3077; actual 3077
  - Case 25: expected 960; actual 960
- JavaScript: sample-tested — 25 reproducible sample/custom case(s) passed; expected output(s): 2858, 20, 373, 0, 247, 5, 1304, 12482, 0, 860, 3523, 85, 9, 10068, 10324, 0, 15839, 447, 12760, 17403, 1995, 5146, 159, 3077, 960.
  - Case 1: expected 2858; actual 2858
  - Case 2: expected 20; actual 20
  - Case 3: expected 373; actual 373
  - Case 4: expected 0; actual 0
  - Case 5: expected 247; actual 247
  - Case 6: expected 5; actual 5
  - Case 7: expected 1304; actual 1304
  - Case 8: expected 12482; actual 12482
  - Case 9: expected 0; actual 0
  - Case 10: expected 860; actual 860
  - Case 11: expected 3523; actual 3523
  - Case 12: expected 85; actual 85
  - Case 13: expected 9; actual 9
  - Case 14: expected 10068; actual 10068
  - Case 15: expected 10324; actual 10324
  - Case 16: expected 0; actual 0
  - Case 17: expected 15839; actual 15839
  - Case 18: expected 447; actual 447
  - Case 19: expected 12760; actual 12760
  - Case 20: expected 17403; actual 17403
  - Case 21: expected 1995; actual 1995
  - Case 22: expected 5146; actual 5146
  - Case 23: expected 159; actual 159
  - Case 24: expected 3077; actual 3077
  - Case 25: expected 960; actual 960
- C++: sample-tested — 25 reproducible sample/custom case(s) passed; expected output(s): 2858, 20, 373, 0, 247, 5, 1304, 12482, 0, 860, 3523, 85, 9, 10068, 10324, 0, 15839, 447, 12760, 17403, 1995, 5146, 159, 3077, 960.
  - Case 1: expected 2858; actual 2858
  - Case 2: expected 20; actual 20
  - Case 3: expected 373; actual 373
  - Case 4: expected 0; actual 0
  - Case 5: expected 247; actual 247
  - Case 6: expected 5; actual 5
  - Case 7: expected 1304; actual 1304
  - Case 8: expected 12482; actual 12482
  - Case 9: expected 0; actual 0
  - Case 10: expected 860; actual 860
  - Case 11: expected 3523; actual 3523
  - Case 12: expected 85; actual 85
  - Case 13: expected 9; actual 9
  - Case 14: expected 10068; actual 10068
  - Case 15: expected 10324; actual 10324
  - Case 16: expected 0; actual 0
  - Case 17: expected 15839; actual 15839
  - Case 18: expected 447; actual 447
  - Case 19: expected 12760; actual 12760
  - Case 20: expected 17403; actual 17403
  - Case 21: expected 1995; actual 1995
  - Case 22: expected 5146; actual 5146
  - Case 23: expected 159; actual 159
  - Case 24: expected 3077; actual 3077
  - Case 25: expected 960; actual 960

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
