# 2023 · Day 20: Pulse Propagation

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/20

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A collection of connected modules must send the right pulse to start a machine. Each module reacts to pulses differently and remembers just enough to affect future presses.

## Part 1 — Problem
Multiply low/high pulse counts after 1000 button presses.

### Proposed solution / implementation approach
FIFO simulate broadcaster, flip-flop and conjunction state updates.

Use a FIFO queue and count every delivered pulse, including the button press and pulses to sinks. Flip-flops toggle only on a low input. A conjunction updates only the sender’s stored value, then checks its full memory. Multiply the low and high totals after 1000 complete presses.

### Expected outcome
The two published networks yield 32000000 and 11687500 after 1000 presses.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 32000000, 11687500, 5.
  - Case 1: expected 32000000; actual 32000000
  - Case 2: expected 11687500; actual 11687500
  - Case 3: expected 5; actual 5; arguments: --presses 2
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 32000000, 11687500, 5.
  - Case 1: expected 32000000; actual 32000000
  - Case 2: expected 11687500; actual 11687500
  - Case 3: expected 5; actual 5; arguments: --presses 2
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 32000000, 11687500, 5.
  - Case 1: expected 32000000; actual 32000000
  - Case 2: expected 11687500; actual 11687500
  - Case 3: expected 5; actual 5; arguments: --presses 2

## Part 2 — Problem
Find first low pulse to rx.

### Proposed solution / implementation approach
Detect full network cycles or analyze independent feeder periods/phases and combine congruences, verify topology.

Simulate whole presses and detect repeated boundary states. If rx has one conjunction parent with disjoint, non-feedback feeder cones, record a cycle for each feeder plus its retained input bit. Replay gate-event order via pulse depth and ordered paths. Use generalized congruences to intersect the phases that make every gate bit high at one exact incoming event. Unsupported shared topologies instead use full-state cycle detection.

### Expected outcome
In the independent ring fixture a low pulse first reaches rx on press 22, after both feeder cycles have already been found.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 2, 1, 3, -1, 2, 2, 22.
  - Case 1: expected 2; actual 2
  - Case 2: expected 1; actual 1
  - Case 3: expected 3; actual 3
  - Case 4: expected -1; actual -1
  - Case 5: expected 2; actual 2
  - Case 6: expected 2; actual 2
  - Case 7: expected 22; actual 22
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 2, 1, 3, -1, 2, 2, 22.
  - Case 1: expected 2; actual 2
  - Case 2: expected 1; actual 1
  - Case 3: expected 3; actual 3
  - Case 4: expected -1; actual -1
  - Case 5: expected 2; actual 2
  - Case 6: expected 2; actual 2
  - Case 7: expected 22; actual 22
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 2, 1, 3, -1, 2, 2, 22.
  - Case 1: expected 2; actual 2
  - Case 2: expected 1; actual 1
  - Case 3: expected 3; actual 3
  - Case 4: expected -1; actual -1
  - Case 5: expected 2; actual 2
  - Case 6: expected 2; actual 2
  - Case 7: expected 22; actual 22

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
