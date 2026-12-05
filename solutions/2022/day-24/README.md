# 2022 · Day 24: Blizzard Basin

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/24

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The route through a narrow valley crosses winds that repeatedly wrap around the interior. After the first crossing, make the return journey and cross again.

## Part 1 — Problem
Find earliest arrival through moving hazards.

### Proposed solution / implementation approach
Precompute blocked sets modulo lcm(interior width,height); BFS on location and time phase including wait.

Run breadth-first search over position and arrival minute, including the option to wait. A blizzard's starting cell is found by reversing its motion modulo the relevant dimension. Since the entire field repeats after the least common multiple of the two interior dimensions, retain only the position and phase in the visited set.

### Expected outcome
The published valley takes 18 minutes to cross once.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 18, 5, 6, 6.
  - Case 1: expected 18; actual 18
  - Case 2: expected 5; actual 5
  - Case 3: expected 6; actual 6
  - Case 4: expected 6; actual 6
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 18, 5, 6, 6.
  - Case 1: expected 18; actual 18
  - Case 2: expected 5; actual 5
  - Case 3: expected 6; actual 6
  - Case 4: expected 6; actual 6
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 18, 5, 6, 6.
  - Case 1: expected 18; actual 18
  - Case 2: expected 5; actual 5
  - Case 3: expected 6; actual 6
  - Case 4: expected 6; actual 6

## Part 2 — Problem
Travel there, back, then there again.

### Proposed solution / implementation approach
Chain three time-aware BFS trips using previous arrival time.

Run the search from entrance to exit, back to the entrance, and finally to the exit again. Start each leg at the previous arrival minute so that the time-dependent blizzards continue moving normally.

### Expected outcome
All three legs of the same route take a total of 54 minutes.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 54, 15, 18, 18.
  - Case 1: expected 54; actual 54
  - Case 2: expected 15; actual 15
  - Case 3: expected 18; actual 18
  - Case 4: expected 18; actual 18
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 54, 15, 18, 18.
  - Case 1: expected 54; actual 54
  - Case 2: expected 15; actual 15
  - Case 3: expected 18; actual 18
  - Case 4: expected 18; actual 18
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 54, 15, 18, 18.
  - Case 1: expected 54; actual 54
  - Case 2: expected 15; actual 15
  - Case 3: expected 18; actual 18
  - Case 4: expected 18; actual 18

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
