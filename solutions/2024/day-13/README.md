# 2024 · Day 13: Claw Contraption

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/13

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The resort arcade has unusually simple claw machines: two paid buttons shift the claw along fixed vectors.

## Part 1 — Problem
Find minimum token costs for button equations with press limits.

### Proposed solution / implementation approach
Solve 2x2 integer linear system; check nonnegative integer solutions and bounds, handle degenerate case.

For a nonzero determinant, Cramer's rule gives the sole rational press pair. Retain it only when both divisions are exact and the counts are nonnegative and no greater than 100. With parallel buttons, reject an off-line prize, reduce to a one-dimensional linear Diophantine equation, and optimize the token cost over the bounded interval.

### Expected outcome
With unit horizontal and vertical buttons, (100,7) costs 307 tokens while (101,0) is rejected by the cap.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 307, 14, 24, 1831, 1941, 2471.
  - Case 1: expected 307; actual 307
  - Case 2: expected 14; actual 14
  - Case 3: expected 24; actual 24
  - Case 4: expected 1831; actual 1831
  - Case 5: expected 1941; actual 1941
  - Case 6: expected 2471; actual 2471
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 307, 14, 24, 1831, 1941, 2471.
  - Case 1: expected 307; actual 307
  - Case 2: expected 14; actual 14
  - Case 3: expected 24; actual 24
  - Case 4: expected 1831; actual 1831
  - Case 5: expected 1941; actual 1941
  - Case 6: expected 2471; actual 2471
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 307, 14, 24, 1831, 1941, 2471.
  - Case 1: expected 307; actual 307
  - Case 2: expected 14; actual 14
  - Case 3: expected 24; actual 24
  - Case 4: expected 1831; actual 1831
  - Case 5: expected 1941; actual 1941
  - Case 6: expected 2471; actual 2471

## Part 2 — Problem
Add 10^13 to prize coordinates without 100-press limit.

### Proposed solution / implementation approach
Use exact determinant arithmetic and minimize cost for degenerate solutions.

Add 10000000000000 to each prize coordinate and remove the press cap. In the parallel case, the extended gcd gives a particular solution and all solutions differ by integer multiples of a fixed step. Intersect the nonnegative constraints and select the endpoint that minimizes the linear cost 3a+b. C++ checks its supported range before using exact signed-64-bit arithmetic.

### Expected outcome
After the offset the unit-axis machine targeting (100,7) costs 40000000000307 tokens. A separate collinear machine checks minimum-cost button selection at the same large scale.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 40000000000307, 3333333333334, 7500000000007, 2500000000003, 0, 0, 40000000000030.
  - Case 1: expected 40000000000307; actual 40000000000307
  - Case 2: expected 3333333333334; actual 3333333333334
  - Case 3: expected 7500000000007; actual 7500000000007
  - Case 4: expected 2500000000003; actual 2500000000003
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 40000000000030; actual 40000000000030
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 40000000000307, 3333333333334, 7500000000007, 2500000000003, 0, 0, 40000000000030.
  - Case 1: expected 40000000000307; actual 40000000000307
  - Case 2: expected 3333333333334; actual 3333333333334
  - Case 3: expected 7500000000007; actual 7500000000007
  - Case 4: expected 2500000000003; actual 2500000000003
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 40000000000030; actual 40000000000030
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 40000000000307, 3333333333334, 7500000000007, 2500000000003, 0, 0, 40000000000030.
  - Case 1: expected 40000000000307; actual 40000000000307
  - Case 2: expected 3333333333334; actual 3333333333334
  - Case 3: expected 7500000000007; actual 7500000000007
  - Case 4: expected 2500000000003; actual 2500000000003
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 40000000000030; actual 40000000000030

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
