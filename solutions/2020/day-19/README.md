# 2020 · Day 19: Monster Messages

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/19

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A set of numbered rules describes which messages are valid. Some rules combine other rules, and the follow-up introduces rules that can refer back to themselves.

## Part 1 — Problem
Count messages matching grammar rule zero.

### Proposed solution / implementation approach
Memoized parser returning reachable end offsets for rule and start.

From a given starting position, let a rule return every position it could finish at. Literal rules advance one character if they match. For a sequence, carry the possible end positions forward through each child rule; combine results across alternatives. Accept a message only if rule 0 can consume it all.

### Expected outcome
In the custom a/b grammar fixture, only aab matches before the rules are changed. The count is 1.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1

## Part 2 — Problem
Use recursive rules 8 and 11.

### Proposed solution / implementation approach
Use bounded-by-message-length chart parsing or recursive matching with progress.

Replace rules 8 and 11 with the specified recursive alternatives. Their recursive paths consume characters before recurring, so the message length bounds the search. Cache rule and starting position pairs for each message to avoid repeating the same work.

### Expected outcome
With the custom fixture's recursive rules, aab, aaab, and aaabb match. The count is 3.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 3.
  - Case 1: expected 3; actual 3
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 3.
  - Case 1: expected 3; actual 3
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 3.
  - Case 1: expected 3; actual 3

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
