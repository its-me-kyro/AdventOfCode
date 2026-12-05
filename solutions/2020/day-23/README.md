# 2020 · Day 23: Crab Cups

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/23

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Numbered cups form a circle, and each move takes three cups out and reinserts them elsewhere. The larger version calls for enough moves that repeatedly walking the circle would be too slow.

## Part 1 — Problem
Find labels clockwise after cup one after 100 moves.

### Proposed solution / implementation approach
Maintain circular successor array and splice three removed cups after destination.

Store the next label for each cup. Remove three cups by redirecting the current cup's pointer, then insert the chain after the destination label using two more pointer changes. After 100 moves, follow links clockwise from cup 1 and join those labels.

### Expected outcome
The starting order 389125467 gives 67384529 clockwise after cup 1 following 100 moves.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 67384529.
  - Case 1: expected 67384529; actual 67384529
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 67384529.
  - Case 1: expected 67384529; actual 67384529
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 67384529.
  - Case 1: expected 67384529; actual 67384529

## Part 2 — Problem
Use million cups and ten million moves.

### Proposed solution / implementation approach
Use same O(1) successor updates and multiply two successors of one.

Extend the labels to one million and run ten million moves with the same pointer structure. Finding the destination skips only the three removed cups, and each move changes a constant number of links. Multiply the two labels that follow cup 1 at the end.

### Expected outcome
The same starting order, expanded and run with the full Part 2 settings, gives 149245887792.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 149245887792.
  - Case 1: expected 149245887792; actual 149245887792
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 149245887792.
  - Case 1: expected 149245887792; actual 149245887792
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 149245887792.
  - Case 1: expected 149245887792; actual 149245887792

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
