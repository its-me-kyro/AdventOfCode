# 2020 · Day 15: Rambunctious Recitation

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/15

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The elves play a number game in which each new choice depends on the previous appearances of the number they just spoke. Calculate what they say at two distant turns.

## Part 1 — Problem
Find 2020th number of memory game.

### Proposed solution / implementation approach
Track last occurrence turns excluding current spoken number.

Record the latest prior turn for each number, leaving the current turn out of the lookup. If there is no earlier occurrence, the next number is zero. Otherwise subtract that earlier turn from the current turn, update the table, and keep going through turn 2020.

### Expected outcome
Starting with 0,3,6 gives 436 at turn 2020.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 436, 1.
  - Case 1: expected 436; actual 436
  - Case 2: expected 1; actual 1
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 436, 1.
  - Case 1: expected 436; actual 436
  - Case 2: expected 1; actual 1
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 436, 1.
  - Case 1: expected 436; actual 436
  - Case 2: expected 1; actual 1

## Part 2 — Problem
Find 30 millionth number.

### Proposed solution / implementation approach
Use dense integer array of last turns for speed, updating in O(n).

Use the same update for thirty million turns. Track just the latest prior turn, not the whole sequence. A compact array handles numbers inside the target range, with a map available for starting values outside it in implementations that need one.

### Expected outcome
Starting with 0,3,6 gives 175594 at turn 30,000,000.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 175594.
  - Case 1: expected 175594; actual 175594
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 175594.
  - Case 1: expected 175594; actual 175594
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 175594.
  - Case 1: expected 175594; actual 175594

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
