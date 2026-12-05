# 2024 · Day 03: Mull It Over

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/3

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A corrupted instruction stream contains valid multiplication instructions mixed with noise. Later you must also track when multiplication is enabled.

## Part 1 — Problem
Sum valid mul(a,b) operations in corrupted text.

### Proposed solution / implementation approach
Regex match exact syntax with 1–3 digit operands and multiply.

Scan for well-formed multiplication instructions and accept only operands with the allowed digit length. Multiply each valid pair and add the products.

### Expected outcome
The first reproducible fixture gives 161. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 161.
  - Case 1: expected 161; actual 161
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 161.
  - Case 1: expected 161; actual 161
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 161.
  - Case 1: expected 161; actual 161

## Part 2 — Problem
Respect do() and don't() toggles.

### Proposed solution / implementation approach
Scan instruction tokens in order with enabled Boolean state.

Scan multiplication instructions and enable/disable controls as one ordered token stream. Update the current enabled flag at control tokens and count a product only while enabled.

### Expected outcome
The first reproducible fixture gives 48. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 48.
  - Case 1: expected 48; actual 48
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 48.
  - Case 1: expected 48; actual 48
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 48.
  - Case 1: expected 48; actual 48

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
