# 2016 · Day 10: Balance Bots

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/10

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Inside a factory, small robots pass marked chips from station to station. Tracing the chip movements reveals which machine performed a particular comparison and which containers received the resulting chips.

## Part 1 — Problem
Identify bot comparing chips 17 and 61.

### Proposed solution / implementation approach
Queue bots with two chips; distribute lower/higher to configured destinations.

Read all routing rules and initial chip placements first. Whenever a bot has two chips, queue it for processing. Inspect its lower and higher chip before clearing its holdings, then route the chips in that order. The desired comparison is detected at the instant the bot holds both requested values.

### Expected outcome
Official example: the bot that compares 2 and 5 is bot 2. Run with --chips 2 5.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 42.
  - Case 1: expected 2; actual 2; arguments: --chips 2 5
  - Case 2: expected 42; actual 42
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 42.
  - Case 1: expected 2; actual 2; arguments: --chips 2 5
  - Case 2: expected 42; actual 42
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 42.
  - Case 1: expected 2; actual 2; arguments: --chips 2 5
  - Case 2: expected 42; actual 42

## Part 2 — Problem
Multiply outputs 0, 1 and 2.

### Proposed solution / implementation approach
Continue event simulation and read those bins.

Use the same event queue, but do not stop at a comparison. Sending a chip to another bot can create work; placing one in an output leaves it there. Once all eligible bots have acted, read the one chip in each specified bin and multiply the three values.

### Expected outcome
The same sample puts 5, 2 and 3 in bins 0, 1 and 2; the verified product is 30.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 30, 5185.
  - Case 1: expected 30; actual 30
  - Case 2: expected 5185; actual 5185
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 30, 5185.
  - Case 1: expected 30; actual 30
  - Case 2: expected 5185; actual 5185
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 30, 5185.
  - Case 1: expected 30; actual 30
  - Case 2: expected 5185; actual 5185

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
