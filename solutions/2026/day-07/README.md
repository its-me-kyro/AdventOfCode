# 2026 · Day 07: Lava Flows

Release: 26.8

## Original story and official problem
https://adventofcode.com/2026/day/7

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The train stops below a volcano. The Elves need to locate a spare shovel using a set of clues about named positions.

## Part 1 — Problem
Find the coordinates of SHOVEL from fixed positions, offsets and midpoints.

### Proposed solution / implementation approach
Write each clue as a linear equation and use sparse elimination on the equations connected to SHOVEL.

Translate each instruction into a linear equation. A fixed position gives one variable, an offset gives a difference, and a midpoint Z of A and B gives 2Z−A−B=0. The coefficients are the same for both axes; only their right-hand sides differ. Keep only equations connected to SHOVEL, then cancel the leading variable of each row using a saved row with the same leading variable. Put SHOVEL last in the variable order, so its pivot row contains no other unknowns. Divide both right-hand sides by that row's coefficient and print x,y.

### Expected outcome
The organizer's public example gives the answer 10185,13797. The test suite also checks original examples, including a midpoint with an unrelated unknown location.

### Source code
- [Python](part-1/python/solution.py) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [JavaScript](part-1/javascript/solution.js) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [C++](part-1/cpp/solution.cpp) — Project contribution; see contribution credit; Archive credit: @its-me-kyro

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 14,38, -2,0, -12,30, 423,21.
  - Case 1: expected 14,38; actual 14,38
  - Case 2: expected -2,0; actual -2,0
  - Case 3: expected -12,30; actual -12,30
  - Case 4: expected 423,21; actual 423,21
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 14,38, -2,0, -12,30, 423,21.
  - Case 1: expected 14,38; actual 14,38
  - Case 2: expected -2,0; actual -2,0
  - Case 3: expected -12,30; actual -12,30
  - Case 4: expected 423,21; actual 423,21
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 14,38, -2,0, -12,30, 423,21.
  - Case 1: expected 14,38; actual 14,38
  - Case 2: expected -2,0; actual -2,0
  - Case 3: expected -12,30; actual -12,30
  - Case 4: expected 423,21; actual 423,21

## Part 2 — Problem
Find the coordinates of the location literally named X, even when multiple clues name the same location.

### Proposed solution / implementation approach
Order X last and eliminate other variables using exact integer row operations. Read X from its pivot row.

Use the same equations with X as the target. One name can occur in multiple rules, and you may have to use a midpoint or offset backward. Keeping all equations in X's component captures these independent constraints instead of letting a new rule overwrite an old one. Cross-multiplication cancels variables without rounding. After each step, divide the row and its right-hand sides by their greatest common divisor to limit number growth. The sparse representation stores only nonzero terms; worst-case elimination takes cubic arithmetic operations in the number of variables for a square system.

### Expected outcome
In a custom test, X is halfway between a point at (10, 10) and a point 6 units east and 8 units south of X (using positive y for north). Working backward gives X=(16, 2), so the program prints 16,2. This is not an organizer sample.

### Source code
- [Python](part-2/python/solution.py) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [JavaScript](part-2/javascript/solution.js) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [C++](part-2/cpp/solution.cpp) — Project contribution; see contribution credit; Archive credit: @its-me-kyro

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 16,2, 32,24, 5,-1, 1000000000000000000000000000023,-123449999999999999999999999500, 423,21.
  - Case 1: expected 16,2; actual 16,2
  - Case 2: expected 32,24; actual 32,24
  - Case 3: expected 5,-1; actual 5,-1
  - Case 4: expected 1000000000000000000000000000023,-123449999999999999999999999500; actual 1000000000000000000000000000023,-123449999999999999999999999500
  - Case 5: expected 423,21; actual 423,21
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 16,2, 32,24, 5,-1, 1000000000000000000000000000023,-123449999999999999999999999500, 423,21.
  - Case 1: expected 16,2; actual 16,2
  - Case 2: expected 32,24; actual 32,24
  - Case 3: expected 5,-1; actual 5,-1
  - Case 4: expected 1000000000000000000000000000023,-123449999999999999999999999500; actual 1000000000000000000000000000023,-123449999999999999999999999500
  - Case 5: expected 423,21; actual 423,21
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 16,2, 32,24, 5,-1, 1000000000000000000000000000023,-123449999999999999999999999500, 423,21.
  - Case 1: expected 16,2; actual 16,2
  - Case 2: expected 32,24; actual 32,24
  - Case 3: expected 5,-1; actual 5,-1
  - Case 4: expected 1000000000000000000000000000023,-123449999999999999999999999500; actual 1000000000000000000000000000023,-123449999999999999999999999500
  - Case 5: expected 423,21; actual 423,21

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
