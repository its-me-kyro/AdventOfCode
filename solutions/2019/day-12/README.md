# 2019 · Day 12: The N-Body Problem

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/12

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Four moons around Jupiter are moving through space ahead of the spacecraft. Their initial positions are known, so the crew models gravity to anticipate where they will be.

## Part 1 — Problem
Compute total energy after 1000 steps.

### Proposed solution / implementation approach
Apply pairwise gravity then position updates, sum potential*kinetic energy.

For each pair of moons and each coordinate, move their velocities by one unit toward each other if their positions differ. Finish all velocity changes before moving any moon. For the final energy, multiply each moon’s summed absolute position coordinates by its summed absolute velocity coordinates, then add the products.

### Expected outcome
The first four-moon example has total energy 179 after --steps 10.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 179, 1940, 0.
  - Case 1: expected 179; actual 179; arguments: --steps 10
  - Case 2: expected 1940; actual 1940; arguments: --steps 100
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 179, 1940, 0.
  - Case 1: expected 179; actual 179; arguments: --steps 10
  - Case 2: expected 1940; actual 1940; arguments: --steps 100
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 179, 1940, 0.
  - Case 1: expected 179; actual 179; arguments: --steps 10
  - Case 2: expected 1940; actual 1940; arguments: --steps 100
  - Case 3: expected 0; actual 0

## Part 2 — Problem
Find first repeat of initial system.

### Proposed solution / implementation approach
Find independent axis periods and take LCM.

The x, y, and z simulations do not interact, so find the number of steps for each axis’s full position-and-velocity state to return. The overall state first returns after the least common multiple of those three periods.

### Expected outcome
The same system first repeats after 2,772 steps.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 2772, 4686774924, 1.
  - Case 1: expected 2772; actual 2772
  - Case 2: expected 4686774924; actual 4686774924
  - Case 3: expected 1; actual 1
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 2772, 4686774924, 1.
  - Case 1: expected 2772; actual 2772
  - Case 2: expected 4686774924; actual 4686774924
  - Case 3: expected 1; actual 1
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 2772, 4686774924, 1.
  - Case 1: expected 2772; actual 2772
  - Case 2: expected 4686774924; actual 4686774924
  - Case 3: expected 1; actual 1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
