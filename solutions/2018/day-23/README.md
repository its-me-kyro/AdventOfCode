# 2018 · Day 23: Experimental Emergency Teleportation

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/23

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Signals from a swarm of nanobots define Manhattan-distance coverage. Find the most reliably covered point and prefer locations near the origin.

## Part 1 — Problem
Count bots within strongest bot's radius.

### Proposed solution / implementation approach
Find maximum radius and test Manhattan distances.

Find a bot with maximum radius and count whose center coordinates lie within that radius, including the bot itself.

### Expected outcome
Seven bots lie within the strongest bot’s radius in the published small fixture.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 7.
  - Case 1: expected 7; actual 7
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 7.
  - Case 1: expected 7; actual 7
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 7.
  - Case 1: expected 7; actual 7

## Part 2 — Problem
Find point in most ranges nearest origin.

### Proposed solution / implementation approach
Branch-and-bound cubes prioritized by possible bot count, minimum origin distance and size.

Cover every potentially useful point with a power-of-two cube. Rank cubes by the number of bot ranges that can intersect them and then by the minimum attainable origin distance. Split cubes until the best candidate is a single point; the bounds show no other remaining cube can yield a better answer.

### Expected outcome
In a custom case with two disjoint radius-one ranges centered at −3 and 7 on the x-axis, the best achievable origin distance is 2.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 36, 2, 3.
  - Case 1: expected 36; actual 36
  - Case 2: expected 2; actual 2
  - Case 3: expected 3; actual 3
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 36, 2, 3.
  - Case 1: expected 36; actual 36
  - Case 2: expected 2; actual 2
  - Case 3: expected 3; actual 3
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 36, 2, 3.
  - Case 1: expected 36; actual 36
  - Case 2: expected 2; actual 2
  - Case 3: expected 3; actual 3

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
