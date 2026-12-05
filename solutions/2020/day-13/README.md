# 2020 · Day 13: Shuttle Search

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/13

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
At an airport, a shuttle schedule lists the buses that are running and skips those that are unavailable. First find a ride after your arrival; then find a departure pattern that lines up with every listed offset.

## Part 1 — Problem
Find earliest bus and wait product.

### Proposed solution / implementation approach
Compute wait=(-timestamp) mod bus ID and minimize.

Compute how long you would wait for each active bus: take the negative arrival time modulo that bus's interval. This yields zero for an immediate departure. Choose the shortest wait and multiply by its bus ID.

### Expected outcome
With arrival time 939 and schedule 7,13,x,x,59,x,31,19, bus 59 leaves after 5 minutes. The product is 295.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 295.
  - Case 1: expected 295; actual 295
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 295.
  - Case 1: expected 295; actual 295
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 295.
  - Case 1: expected 295; actual 295

## Part 2 — Problem
Find timestamp meeting offset congruences.

### Proposed solution / implementation approach
Incrementally combine t=-offset mod bus using CRT and LCM.

Each bus at offset i imposes t + i divisible by its bus ID. Match the buses one at a time, stepping by the least common multiple of those already matched so their constraints stay true. After incorporating the last bus, the first matching time is the answer.

### Expected outcome
The same schedule's first offset-aligned timestamp is 1068781.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1068781.
  - Case 1: expected 1068781; actual 1068781
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1068781.
  - Case 1: expected 1068781; actual 1068781
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1068781.
  - Case 1: expected 1068781; actual 1068781

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
