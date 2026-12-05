# 2015 · Day 14: Reindeer Olympics

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/14

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The workshop stages a reindeer race. The contestants alternate between flying at a fixed speed and resting, and two scoring systems reward different kinds of leads.

## Part 1 — Problem
Find maximum distance after 2503 seconds.

### Proposed solution / implementation approach
Compute full fly/rest cycles plus remaining flying seconds.

For each runner, divide the race duration by the sum of the flight and rest durations. Every complete cycle contributes the full flight time. In the remainder, the runner flies for the smaller of the remainder and their flight time. Multiply the total flight seconds by speed and take the maximum distance across runners. The real puzzle uses 2,503 seconds; the optional duration flag in these implementations allows the shorter examples to be tested.

### Expected outcome
The official pair of race schedules gives a winning distance of 1,120 at 1,000 seconds. A one-runner fixture also checks the default 2,503-second duration.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1120, 2, 3756.
  - Case 1: expected 1120; actual 1120; arguments: --seconds 1000
  - Case 2: expected 2; actual 2; arguments: --seconds 2
  - Case 3: expected 3756; actual 3756
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1120, 2, 3756.
  - Case 1: expected 1120; actual 1120; arguments: --seconds 1000
  - Case 2: expected 2; actual 2; arguments: --seconds 2
  - Case 3: expected 3756; actual 3756
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1120, 2, 3756.
  - Case 1: expected 1120; actual 1120; arguments: --seconds 1000
  - Case 2: expected 2; actual 2; arguments: --seconds 2
  - Case 3: expected 3756; actual 3756

## Part 2 — Problem
Award each second's leaders a point.

### Proposed solution / implementation approach
Simulate times, award all tied leaders, and take maximum score.

For every second from 1 through the race duration, compute each runner’s cumulative distance using the same formula. Find the current maximum, award one point to every runner at that maximum, and continue to the next second. Ties count for all leaders and the starting position at second zero earns no points. Return the highest accumulated total. The running time is proportional to the number of runners times the duration, with one score per runner.

### Expected outcome
At the same 1,000-second finish, the leading points score is 689. A two-second fixture checks that both leaders score on a tied second.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 689, 2, 2503.
  - Case 1: expected 689; actual 689; arguments: --seconds 1000
  - Case 2: expected 2; actual 2; arguments: --seconds 2
  - Case 3: expected 2503; actual 2503
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 689, 2, 2503.
  - Case 1: expected 689; actual 689; arguments: --seconds 1000
  - Case 2: expected 2; actual 2; arguments: --seconds 2
  - Case 3: expected 2503; actual 2503
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 689, 2, 2503.
  - Case 1: expected 689; actual 689; arguments: --seconds 1000
  - Case 2: expected 2; actual 2; arguments: --seconds 2
  - Case 3: expected 2503; actual 2503

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
