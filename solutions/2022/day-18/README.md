# 2022 · Day 18: Boiling Boulders

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/18

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A scan describes a cluster of lava cubes. First count all unshared faces, then distinguish the faces that outside air can actually reach.

## Part 1 — Problem
Count exposed lava cube faces.

### Proposed solution / implementation approach
For each cube count missing six neighbors.

Put every cube coordinate in a set. For each cube, examine its six face-neighbors and count a surface whenever the adjacent coordinate is not another cube.

### Expected outcome
The published droplet has 64 unshared faces. A hollow 3×3×3 test cube has 60.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 64, 60, 62, 10, 0.
  - Case 1: expected 64; actual 64
  - Case 2: expected 60; actual 60
  - Case 3: expected 62; actual 62
  - Case 4: expected 10; actual 10
  - Case 5: expected 0; actual 0
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 64, 60, 62, 10, 0.
  - Case 1: expected 64; actual 64
  - Case 2: expected 60; actual 60
  - Case 3: expected 62; actual 62
  - Case 4: expected 10; actual 10
  - Case 5: expected 0; actual 0
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 64, 60, 62, 10, 0.
  - Case 1: expected 64; actual 64
  - Case 2: expected 60; actual 60
  - Case 3: expected 62; actual 62
  - Case 4: expected 10; actual 10
  - Case 5: expected 0; actual 0

## Part 2 — Problem
Count only exterior surface.

### Proposed solution / implementation approach
Flood-fill air in padded bounding box and count faces adjacent to reachable air.

Pad the droplet’s bounding box by one cell on every side and flood-fill air through face-neighbors from a corner of that padded box. For each step into an adjacent cube, count one outside face instead of entering it. Enclosed cavities are never visited.

### Expected outcome
The published droplet has 58 exterior faces. The enclosed cavity leaves the hollow custom cube with 54 exterior faces.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 58, 54, 62, 10, 0.
  - Case 1: expected 58; actual 58
  - Case 2: expected 54; actual 54
  - Case 3: expected 62; actual 62
  - Case 4: expected 10; actual 10
  - Case 5: expected 0; actual 0
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 58, 54, 62, 10, 0.
  - Case 1: expected 58; actual 58
  - Case 2: expected 54; actual 54
  - Case 3: expected 62; actual 62
  - Case 4: expected 10; actual 10
  - Case 5: expected 0; actual 0
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 58, 54, 62, 10, 0.
  - Case 1: expected 58; actual 58
  - Case 2: expected 54; actual 54
  - Case 3: expected 62; actual 62
  - Case 4: expected 10; actual 10
  - Case 5: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
