# 2015 · Day 07: Some Assembly Required

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/7

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Santa gives Bobby a circuit kit. The parts list tells you how wires and gates connect, but you have to work out the signal that reaches the output wire.

## Part 1 — Problem
Evaluate wire a in a circuit of bitwise gates.

### Proposed solution / implementation approach
Parse dependency expressions and memoize recursive 16-bit evaluation.

Parse each line into an output wire and its input expression. Start with wire a and recursively evaluate the wires it depends on. Memoize each completed signal so a wire feeding multiple gates is evaluated once. Reduce every result to its low 16 bits, including complements and intermediate shifts, so later gates see the value that actually travels on the wire.

### Expected outcome
With 1 feeding b, b shifted left by 1 feeding x, and x OR 1 feeding a, the output a is 3.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 65412, 3, 255, 0.
  - Case 1: expected 65412; actual 65412
  - Case 2: expected 3; actual 3
  - Case 3: expected 255; actual 255
  - Case 4: expected 0; actual 0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 65412, 3, 255, 0.
  - Case 1: expected 65412; actual 65412
  - Case 2: expected 3; actual 3
  - Case 3: expected 255; actual 255
  - Case 4: expected 0; actual 0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 65412, 3, 255, 0.
  - Case 1: expected 65412; actual 65412
  - Case 2: expected 3; actual 3
  - Case 3: expected 255; actual 255
  - Case 4: expected 0; actual 0

## Part 2 — Problem
Recompute a after overriding b with the first answer.

### Proposed solution / implementation approach
Clear memoization, replace b, and evaluate again.

Evaluate wire a as in Part 1 and save its value. In a second evaluation, treat wire b as a constant equal to that value, even if the original instructions defined it differently. Start with an empty memo table: cached downstream results from the first evaluation were computed using the old value of b.

### Expected outcome
In the same small circuit, replacing b with the Part 1 result (3) changes a to 7.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 65412, 7, 255, 0.
  - Case 1: expected 65412; actual 65412
  - Case 2: expected 7; actual 7
  - Case 3: expected 255; actual 255
  - Case 4: expected 0; actual 0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 65412, 7, 255, 0.
  - Case 1: expected 65412; actual 65412
  - Case 2: expected 7; actual 7
  - Case 3: expected 255; actual 255
  - Case 4: expected 0; actual 0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 65412, 7, 255, 0.
  - Case 1: expected 65412; actual 65412
  - Case 2: expected 7; actual 7
  - Case 3: expected 255; actual 255
  - Case 4: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
