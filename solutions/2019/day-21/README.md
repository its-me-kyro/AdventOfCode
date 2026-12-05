# 2019 · Day 21: Springdroid Adventure

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/21

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The springdroid reads ground sensors before deciding whether to jump over a hole. You send it a short boolean script rather than steering it directly.

## Part 1 — Problem
Program robot to jump safely over holes.

### Proposed solution / implementation approach
Construct Boolean logic for landing D and hole in A/B/C; translate to SpringScript and run WALK.

Combine the near sensors into a request to jump whenever A, B, or C is a hole. Require safe ground at D so a jump lands safely. Send the instructions followed by WALK.

### Expected outcome
An independent VM validates the full WALK program and returns 7111; the jump expression was also checked across all 512 sensor assignments.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 7111, 12001.
  - Case 1: expected 7111; actual 7111
  - Case 2: expected 12001; actual 12001
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 7111, 12001.
  - Case 1: expected 7111; actual 7111
  - Case 2: expected 12001; actual 12001
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 7111, 12001.
  - Case 1: expected 7111; actual 7111
  - Case 2: expected 12001; actual 12001

## Part 2 — Problem
Handle longer terrain with RUN.

### Proposed solution / implementation approach
Add continuation condition E or H to avoid dead-end landings, translate to instructions.

Keep the safe landing condition and require a way to continue: E permits a step after landing, or H permits a further jump. Send the resulting instructions followed by RUN and read the final non-ASCII damage total.

### Expected outcome
An independent VM validates the full RUN program and returns 7112; all 512 sensor assignments were checked separately.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 7112, 12002.
  - Case 1: expected 7112; actual 7112
  - Case 2: expected 12002; actual 12002
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 7112, 12002.
  - Case 1: expected 7112; actual 7112
  - Case 2: expected 12002; actual 12002
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 7112, 12002.
  - Case 1: expected 7112; actual 7112
  - Case 2: expected 12002; actual 12002

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
