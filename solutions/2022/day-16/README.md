# 2022 · Day 16: Proboscidea Volcanium

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/16

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The expedition finds a network of valves that can release pressure. There is time to open only some of them, and an elephant can eventually help with the work.

## Part 1 — Problem
Maximize pressure released in 30 minutes.

### Proposed solution / implementation approach
Compute shortest paths between useful valves and use bitmask DP over time/location/opened valves.

Use breadth-first search to compute travel distances between the start and positive-flow valves. Enumerate routes that spend travel time plus one minute per opening. An opened valve contributes its rate times the remaining minutes. Discard a state if an equally situated route has already accrued at least as much pressure.

### Expected outcome
The published 30-minute example releases 1651 pressure.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1651, 592, 0.
  - Case 1: expected 1651; actual 1651
  - Case 2: expected 592; actual 592
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1651, 592, 0.
  - Case 1: expected 1651; actual 1651
  - Case 2: expected 592; actual 592
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1651, 592, 0.
  - Case 1: expected 1651; actual 1651
  - Case 2: expected 592; actual 592
  - Case 3: expected 0; actual 0

## Part 2 — Problem
Use two actors for 26 minutes.

### Proposed solution / implementation approach
Compute best score for each mask then maximize disjoint mask pair, using subset maxima.

Compute the best pressure for each exact opened subset in 26 minutes. A subset dynamic program gives the best score obtainable using any subset of a mask. Pair one route’s exact mask with the best route inside its complement, ensuring the two workers never open the same valve.

### Expected outcome
With two independent workers and 26 minutes, the published example releases 1707 pressure.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1707, 539, 0.
  - Case 1: expected 1707; actual 1707
  - Case 2: expected 539; actual 539
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1707, 539, 0.
  - Case 1: expected 1707; actual 1707
  - Case 2: expected 539; actual 539
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1707, 539, 0.
  - Case 1: expected 1707; actual 1707
  - Case 2: expected 539; actual 539
  - Case 3: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
