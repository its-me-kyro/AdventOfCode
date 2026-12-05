# 2018 · Day 24: Immune System Simulator 20XX

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/24

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The immune system and the infection battle as groups with distinct damage types and priorities. An attack bonus changes how the fight plays out.

## Part 1 — Problem
Find winning army's remaining units.

### Proposed solution / implementation approach
Simulate target selection by effective power and initiative; attack in initiative order.

Let groups select targets by effective power, initiative, and the defender tie rules. Execute attacks by initiative, using the attacker's surviving units at that point. End if one side is gone or a round kills nobody.

### Expected outcome
In the published group-statistics fixture, the infection wins with 5,216 units.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 5216, -1.
  - Case 1: expected 5216; actual 5216
  - Case 2: expected -1; actual -1
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 5216, -1.
  - Case 1: expected 5216; actual 5216
  - Case 2: expected -1; actual -1
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 5216, -1.
  - Case 1: expected 5216; actual 5216
  - Case 2: expected -1; actual -1

## Part 2 — Problem
Find minimum immune boost that wins.

### Proposed solution / implementation approach
Try boosts, detect stalemates when no units die; return first winning boost.

Retry from the same original groups at each increasing immune attack bonus. A stalemated trial cannot count as a win. Checking boosts in order finds the minimum without assuming that every larger boost has the same outcome.

### Expected outcome
The minimum winning boost in that fixture is 1,570, leaving 51 immune units.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 51, 1.
  - Case 1: expected 51; actual 51
  - Case 2: expected 1; actual 1
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 51, 1.
  - Case 1: expected 51; actual 51
  - Case 2: expected 1; actual 1
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 51, 1.
  - Case 1: expected 51; actual 51
  - Case 2: expected 1; actual 1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
