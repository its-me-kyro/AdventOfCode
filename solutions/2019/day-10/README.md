# 2019 · Day 10: Monitoring Station

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/10

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The crew surveys an asteroid field to find a monitoring site. From the best site, a rotating beam then clears the asteroids one at a time.

## Part 1 — Problem
Find asteroid with most visible neighbors.

### Proposed solution / implementation approach
Normalize direction by gcd and count unique vectors per station.

For each possible station, reduce each nonzero direction vector by the greatest common divisor of its coordinate offsets. Every distinct reduced direction represents exactly one visible nearest asteroid.

### Expected outcome
The published compact map has a best visibility count of 8.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 8, 6, 9, 196.
  - Case 1: expected 8; actual 8
  - Case 2: expected 6; actual 6
  - Case 3: expected 9; actual 9
  - Case 4: expected 196; actual 196
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 8, 6, 9, 196.
  - Case 1: expected 8; actual 8
  - Case 2: expected 6; actual 6
  - Case 3: expected 9; actual 9
  - Case 4: expected 196; actual 196
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 8, 6, 9, 196.
  - Case 1: expected 8; actual 8
  - Case 2: expected 6; actual 6
  - Case 3: expected 9; actual 9
  - Case 4: expected 196; actual 196

## Part 2 — Problem
Find 200th vaporized asteroid.

### Proposed solution / implementation approach
Group by angle clockwise from up, sort by distance and remove nearest in rotations.

Group asteroids by reduced direction and order each group nearest first. Sort directions clockwise from up with half-plane and cross-product comparisons, then take one asteroid per nonempty direction each revolution. Encode the requested hit as 100 times its horizontal coordinate plus its vertical coordinate.

### Expected outcome
The synthetic 19-by-19 map gives 1707 for hit 200, checked against independently sorted ray angles.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 200, 102, 204, 100, 403, 2, 1412, 606, 1707, 13.
  - Case 1: expected 200; actual 200; arguments: --nth 1
  - Case 2: expected 102; actual 102; arguments: --nth 5
  - Case 3: expected 204; actual 204; arguments: --nth 8
  - Case 4: expected 100; actual 100; arguments: --nth 1
  - Case 5: expected 403; actual 403; arguments: --nth 5
  - Case 6: expected 2; actual 2; arguments: --nth 9
  - Case 7: expected 1412; actual 1412; arguments: --nth 1
  - Case 8: expected 606; actual 606; arguments: --nth 139
  - Case 9: expected 1707; actual 1707
  - Case 10: expected 13; actual 13; arguments: --nth 276
- JavaScript: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 200, 102, 204, 100, 403, 2, 1412, 606, 1707, 13.
  - Case 1: expected 200; actual 200; arguments: --nth 1
  - Case 2: expected 102; actual 102; arguments: --nth 5
  - Case 3: expected 204; actual 204; arguments: --nth 8
  - Case 4: expected 100; actual 100; arguments: --nth 1
  - Case 5: expected 403; actual 403; arguments: --nth 5
  - Case 6: expected 2; actual 2; arguments: --nth 9
  - Case 7: expected 1412; actual 1412; arguments: --nth 1
  - Case 8: expected 606; actual 606; arguments: --nth 139
  - Case 9: expected 1707; actual 1707
  - Case 10: expected 13; actual 13; arguments: --nth 276
- C++: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 200, 102, 204, 100, 403, 2, 1412, 606, 1707, 13.
  - Case 1: expected 200; actual 200; arguments: --nth 1
  - Case 2: expected 102; actual 102; arguments: --nth 5
  - Case 3: expected 204; actual 204; arguments: --nth 8
  - Case 4: expected 100; actual 100; arguments: --nth 1
  - Case 5: expected 403; actual 403; arguments: --nth 5
  - Case 6: expected 2; actual 2; arguments: --nth 9
  - Case 7: expected 1412; actual 1412; arguments: --nth 1
  - Case 8: expected 606; actual 606; arguments: --nth 139
  - Case 9: expected 1707; actual 1707
  - Case 10: expected 13; actual 13; arguments: --nth 276

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
