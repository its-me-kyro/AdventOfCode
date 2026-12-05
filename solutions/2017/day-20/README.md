# 2017 · Day 20: Particle Swarm

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/20

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A graphics processor has more simulated particles than it can keep up with. Their motion is given in three dimensions, and you must identify which particle stays closest to the origin and which survive encounters.

## Part 1 — Problem
Find particle staying closest in long run.

### Proposed solution / implementation approach
Compare eventual Manhattan polynomial coefficients derived from acceleration, velocity and position.

After t ticks a coordinate is p + tv + a t(t+1)/2. Multiply by two to compare integer polynomials. At sufficiently large positive t, each coordinate has the sign of its leading nonzero coefficient. Apply that sign to all three coefficients and sum the results across axes. Lexicographically compare the resulting acceleration, linear and constant coefficients; this compares the actual eventual Manhattan distances without choosing an arbitrary horizon.

### Expected outcome
The two-particle public sample returns index 0. An independent fixture with equal acceleration but different signed linear terms returns index 1.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 0, 1, 1.
  - Case 1: expected 0; actual 0
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 0, 1, 1.
  - Case 1: expected 0; actual 0
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 0, 1, 1.
  - Case 1: expected 0; actual 0
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1

## Part 2 — Problem
Count particles remaining after collisions.

### Proposed solution / implementation approach
Solve integer collision times pairwise; process simultaneous collision groups chronologically.

Subtract the two position polynomials on each axis. Find the integer positive roots for every non-identical axis and intersect them. Pair events are processed in increasing tick order. For each tick, identify all pairs whose two endpoints were still alive at its start, then remove every endpoint together. This handles simultaneous collisions, and particles already removed never cause future collisions.

### Expected outcome
The public four-particle sample leaves 1 survivor; a separate test confirms that two particles meeting only at tick 10000 are still removed.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 1, 1, 1, 2, 1, 5, 5, 5.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
  - Case 4: expected 2; actual 2
  - Case 5: expected 1; actual 1
  - Case 6: expected 5; actual 5
  - Case 7: expected 5; actual 5
  - Case 8: expected 5; actual 5
- JavaScript: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 1, 1, 1, 2, 1, 5, 5, 5.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
  - Case 4: expected 2; actual 2
  - Case 5: expected 1; actual 1
  - Case 6: expected 5; actual 5
  - Case 7: expected 5; actual 5
  - Case 8: expected 5; actual 5
- C++: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 1, 1, 1, 2, 1, 5, 5, 5.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
  - Case 4: expected 2; actual 2
  - Case 5: expected 1; actual 1
  - Case 6: expected 5; actual 5
  - Case 7: expected 5; actual 5
  - Case 8: expected 5; actual 5

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
