# 2024 · Day 15: Warehouse Woes

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/15

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An erratic warehouse robot is rearranging the lanternfish’s storage. You use its movement log to discover where the crates ultimately stop.

## Part 1 — Problem
Compute GPS sum after robot pushes boxes.

### Proposed solution / implementation approach
Simulate pushes of contiguous box chains if destination free.

Keep walls and crate anchors separate from the robot. If a step reaches a crate, follow the resulting push chain and reject it if its destination hits a wall. Otherwise shift the whole chain, then move the robot. Sum left-coordinate plus one hundred times row for every crate.

### Expected outcome
In the three-crate staggered test, the narrow warehouse score is 609.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 609, 609, 209, 1619, 1407, 1715, 1621, 1721, 1628, 1215, 1621.
  - Case 1: expected 609; actual 609
  - Case 2: expected 609; actual 609
  - Case 3: expected 209; actual 209
  - Case 4: expected 1619; actual 1619
  - Case 5: expected 1407; actual 1407
  - Case 6: expected 1715; actual 1715
  - Case 7: expected 1621; actual 1621
  - Case 8: expected 1721; actual 1721
  - Case 9: expected 1628; actual 1628
  - Case 10: expected 1215; actual 1215
  - Case 11: expected 1621; actual 1621
- JavaScript: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 609, 609, 209, 1619, 1407, 1715, 1621, 1721, 1628, 1215, 1621.
  - Case 1: expected 609; actual 609
  - Case 2: expected 609; actual 609
  - Case 3: expected 209; actual 209
  - Case 4: expected 1619; actual 1619
  - Case 5: expected 1407; actual 1407
  - Case 6: expected 1715; actual 1715
  - Case 7: expected 1621; actual 1621
  - Case 8: expected 1721; actual 1721
  - Case 9: expected 1628; actual 1628
  - Case 10: expected 1215; actual 1215
  - Case 11: expected 1621; actual 1621
- C++: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 609, 609, 209, 1619, 1407, 1715, 1621, 1721, 1628, 1215, 1621.
  - Case 1: expected 609; actual 609
  - Case 2: expected 609; actual 609
  - Case 3: expected 209; actual 209
  - Case 4: expected 1619; actual 1619
  - Case 5: expected 1407; actual 1407
  - Case 6: expected 1715; actual 1715
  - Case 7: expected 1621; actual 1621
  - Case 8: expected 1721; actual 1721
  - Case 9: expected 1628; actual 1628
  - Case 10: expected 1215; actual 1215
  - Case 11: expected 1621; actual 1621

## Part 2 — Problem
Use two-cell-wide boxes.

### Proposed solution / implementation approach
For each push discover all dependent boxes, reject wall collisions, move all simultaneously.

Expand each original column to two cells and represent a crate by its left cell. Check both destination cells of every crate in the push closure; a vertical push may reach two more crates. Use a set to visit each crate once. If any branch hits a wall, leave every crate unchanged. Otherwise clear all moving anchors before inserting their translated positions.

### Expected outcome
In the wider form, a vertical push moves both dependencies and scores 415. Adding a wall on one branch makes the entire push fail and gives 715.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 415, 715, 218, 1731, 1513, 1630, 1641, 1942, 1646, 1136, 1136.
  - Case 1: expected 415; actual 415
  - Case 2: expected 715; actual 715
  - Case 3: expected 218; actual 218
  - Case 4: expected 1731; actual 1731
  - Case 5: expected 1513; actual 1513
  - Case 6: expected 1630; actual 1630
  - Case 7: expected 1641; actual 1641
  - Case 8: expected 1942; actual 1942
  - Case 9: expected 1646; actual 1646
  - Case 10: expected 1136; actual 1136
  - Case 11: expected 1136; actual 1136
- JavaScript: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 415, 715, 218, 1731, 1513, 1630, 1641, 1942, 1646, 1136, 1136.
  - Case 1: expected 415; actual 415
  - Case 2: expected 715; actual 715
  - Case 3: expected 218; actual 218
  - Case 4: expected 1731; actual 1731
  - Case 5: expected 1513; actual 1513
  - Case 6: expected 1630; actual 1630
  - Case 7: expected 1641; actual 1641
  - Case 8: expected 1942; actual 1942
  - Case 9: expected 1646; actual 1646
  - Case 10: expected 1136; actual 1136
  - Case 11: expected 1136; actual 1136
- C++: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 415, 715, 218, 1731, 1513, 1630, 1641, 1942, 1646, 1136, 1136.
  - Case 1: expected 415; actual 415
  - Case 2: expected 715; actual 715
  - Case 3: expected 218; actual 218
  - Case 4: expected 1731; actual 1731
  - Case 5: expected 1513; actual 1513
  - Case 6: expected 1630; actual 1630
  - Case 7: expected 1641; actual 1641
  - Case 8: expected 1942; actual 1942
  - Case 9: expected 1646; actual 1646
  - Case 10: expected 1136; actual 1136
  - Case 11: expected 1136; actual 1136

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
