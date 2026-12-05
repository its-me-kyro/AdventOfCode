# 2019 · Day 07: Amplification Circuit

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/7

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Five programmable amplifiers drive the ship. Try phase settings in a line first, then reconnect the same chain into a feedback loop.

## Part 1 — Problem
Maximize signal through five amplifiers.

### Proposed solution / implementation approach
Try phase permutations 0–4 and run VM sequentially.

Generate all permutations of phases zero through four. Start the first amplifier at signal zero, run each amplifier with its phase and incoming signal, and pass its single output downstream. Keep the highest last signal.

### Expected outcome
One published serial amplifier example reaches 43210.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 43210, 54321, 4.
  - Case 1: expected 43210; actual 43210
  - Case 2: expected 54321; actual 54321
  - Case 3: expected 4; actual 4
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 43210, 54321, 4.
  - Case 1: expected 43210; actual 43210
  - Case 2: expected 54321; actual 54321
  - Case 3: expected 4; actual 4
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 43210, 54321, 4.
  - Case 1: expected 43210; actual 43210
  - Case 2: expected 54321; actual 54321
  - Case 3: expected 4; actual 4

## Part 2 — Problem
Maximize feedback loop signal.

### Proposed solution / implementation approach
Use resumable VMs with queues, permute phases 5–9 until final halt.

Give each virtual machine its own memory and input queue. Resume in round-robin order until it halts, produces output, or awaits input; forward outputs to the next queue, wrapping after amplifier E. Finish when E halts and maximize its most recent output across phases five through nine.

### Expected outcome
One published feedback example reaches 139629729.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 139629729, 18216, -1.
  - Case 1: expected 139629729; actual 139629729
  - Case 2: expected 18216; actual 18216
  - Case 3: expected -1; actual -1
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 139629729, 18216, -1.
  - Case 1: expected 139629729; actual 139629729
  - Case 2: expected 18216; actual 18216
  - Case 3: expected -1; actual -1
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 139629729, 18216, -1.
  - Case 1: expected 139629729; actual 139629729
  - Case 2: expected 18216; actual 18216
  - Case 3: expected -1; actual -1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
