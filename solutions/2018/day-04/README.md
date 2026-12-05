# 2018 · Day 04: Repose Record

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/4

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Outside the prototype workshop, you find timestamped notes about when overnight guards are awake or asleep. These notes can point to the weakest time at the guard post.

## Part 1 — Problem
Find sleepiest guard times most slept minute.

### Proposed solution / implementation approach
Sort events and accumulate per-guard minute histograms.

Sort the timestamps, track the guard on each shift and add one to every minute in each interval from falling asleep up to, but not including, waking. Take the guard with the largest histogram total, and multiply that ID by its highest-count minute.

### Expected outcome
In the shuffled synthetic log, guard 10 sleeps ten minutes on one shift; the earliest tied minute is 2, so the result is 20.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 20, 406.
  - Case 1: expected 20; actual 20
  - Case 2: expected 406; actual 406
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 20, 406.
  - Case 1: expected 20; actual 20
  - Case 2: expected 406; actual 406
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 20, 406.
  - Case 1: expected 20; actual 20
  - Case 2: expected 406; actual 406

## Part 2 — Problem
Find guard/minute with highest frequency overall.

### Proposed solution / implementation approach
Take maximum entry across all histograms.

Use the same minute histograms, but compare every individual guard-and-minute count directly. A guard who sleeps fewer minutes overall can win if they repeatedly sleep at one particular minute.

### Expected outcome
In that log, guard 20 sleeps at minute 5 on three nights, giving 100. A second fixture checks that a shift starting before midnight and sleeping from 00:58 to 00:59 counts only minute 58.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 100, 406.
  - Case 1: expected 100; actual 100
  - Case 2: expected 406; actual 406
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 100, 406.
  - Case 1: expected 100; actual 100
  - Case 2: expected 406; actual 406
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 100, 406.
  - Case 1: expected 100; actual 100
  - Case 2: expected 406; actual 406

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
