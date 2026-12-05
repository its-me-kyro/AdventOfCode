# 2026 · Day 05: Rhythmic Factory

Release: 26.6

## Original story and official problem
https://adventofcode.com/2026/day/5

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
On a stop at a factory to collect supplies for the train, you find the Elves trying to cook lunch with a microwave whose controls do arithmetic instead of behaving like an ordinary keypad.

## Part 1 — Problem
Find the sum of the distinct display values you can reach from zero in at most three button presses.

### Proposed solution / implementation approach
Track newly discovered values one press at a time. Apply every button to each current value and add each display value only once.

Start with 0 in both the frontier and the visited set. Each breadth-first layer adds one button press. For each display in a layer, evaluate the controls for appending digits, multiplying, floor-dividing, replacing digits in the decimal display, reading its octal representation as decimal digits, or deleting the last digit. Only unseen results go into the next layer. A state previously discovered with fewer presses never needs re-expansion: every following button works the same regardless of how the state was reached. Stop after three layers and sum the visited set, including the initial zero.

### Expected outcome
With the organizer’s public example controls, the distinct displays reachable in zero to three presses sum to 4,268. On a custom keypad with only an append-7 button, the sum is 861.

### Source code
- [Python](part-1/python/solution.py) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [JavaScript](part-1/javascript/solution.js) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [C++](part-1/cpp/solution.cpp) — Project contribution; see contribution credit; Archive credit: @its-me-kyro

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 4268, 123, 51, 0, 9900000000000198000000000000990297.
  - Case 1: expected 4268; actual 4268
  - Case 2: expected 123; actual 123
  - Case 3: expected 51; actual 51
  - Case 4: expected 0; actual 0
  - Case 5: expected 9900000000000198000000000000990297; actual 9900000000000198000000000000990297
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 4268, 123, 51, 0, 9900000000000198000000000000990297.
  - Case 1: expected 4268; actual 4268
  - Case 2: expected 123; actual 123
  - Case 3: expected 51; actual 51
  - Case 4: expected 0; actual 0
  - Case 5: expected 9900000000000198000000000000990297; actual 9900000000000198000000000000990297
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 4268, 123, 51, 0, 9900000000000198000000000000990297.
  - Case 1: expected 4268; actual 4268
  - Case 2: expected 123; actual 123
  - Case 3: expected 51; actual 51
  - Case 4: expected 0; actual 0
  - Case 5: expected 9900000000000198000000000000990297; actual 9900000000000198000000000000990297

## Part 2 — Problem
Sum every display value reachable from zero with unlimited button presses, provided the display never exceeds four decimal digits.

### Proposed solution / implementation approach
Run breadth-first search over display values 0 through 9999. Ignore transitions that would overflow and enqueue each reachable value only once.

Treat each display value from 0 through 9,999 as a vertex. Each available button is a directed edge to the value it produces, but an overflowing result is not a legal intermediate state, even if another button could later shrink it. Use a queue and a visited set, starting at zero. Enqueue only valid new values. Every state in the queue is reachable, and when it is exhausted there is no edge from a reached state to another legal unseen state. There are at most 10,000 states; each is expanded at most once, so the number of button evaluations is bounded by 10,000 times the number of controls.

### Expected outcome
On an independently constructed keypad with only an append-7 button, zero, 7, 77, 777, and 7,777 are reachable. Appending again would exceed four digits. Their sum is 8,638. The organizer’s Part 1 example controls give 35,332,647 under Part 2 rules in an independent calculation.

### Source code
- [Python](part-2/python/solution.py) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [JavaScript](part-2/javascript/solution.js) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [C++](part-2/cpp/solution.cpp) — Project contribution; see contribution credit; Archive credit: @its-me-kyro

### Runtime verification
- Python: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 8638, 28065, 11106, 2380427, 2692, 5349505, 3702, 35332647.
  - Case 1: expected 8638; actual 8638
  - Case 2: expected 28065; actual 28065
  - Case 3: expected 11106; actual 11106
  - Case 4: expected 2380427; actual 2380427
  - Case 5: expected 2692; actual 2692
  - Case 6: expected 5349505; actual 5349505
  - Case 7: expected 3702; actual 3702
  - Case 8: expected 35332647; actual 35332647
- JavaScript: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 8638, 28065, 11106, 2380427, 2692, 5349505, 3702, 35332647.
  - Case 1: expected 8638; actual 8638
  - Case 2: expected 28065; actual 28065
  - Case 3: expected 11106; actual 11106
  - Case 4: expected 2380427; actual 2380427
  - Case 5: expected 2692; actual 2692
  - Case 6: expected 5349505; actual 5349505
  - Case 7: expected 3702; actual 3702
  - Case 8: expected 35332647; actual 35332647
- C++: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 8638, 28065, 11106, 2380427, 2692, 5349505, 3702, 35332647.
  - Case 1: expected 8638; actual 8638
  - Case 2: expected 28065; actual 28065
  - Case 3: expected 11106; actual 11106
  - Case 4: expected 2380427; actual 2380427
  - Case 5: expected 2692; actual 2692
  - Case 6: expected 5349505; actual 5349505
  - Case 7: expected 3702; actual 3702
  - Case 8: expected 35332647; actual 35332647

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
