# 2019 · Day 22: Slam Shuffle

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/22

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
While repairs are underway, you practice applying a series of shuffles to a numbered deck. The second challenge scales that deck and the number of repetitions far beyond direct simulation.

## Part 1 — Problem
Find position of card 2019.

### Proposed solution / implementation approach
Compose affine position transforms modulo deck size for reverse/cut/increment.

Represent a card’s current position as an affine expression modulo the deck size. Reversing negates it and subtracts one; cutting subtracts the cut amount; dealing with an increment multiplies it. Compose these transformations in instruction order and evaluate at the queried card.

### Expected outcome
For ten cards, dealing with increment seven and then reversing twice sends card 8 to position 6.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 6, 3, 5, 8, 9, 2449, 6.
  - Case 1: expected 6; actual 6; arguments: --size 10 --rounds 1 --query 8
  - Case 2: expected 3; actual 3; arguments: --size 10 --rounds 1 --query 4
  - Case 3: expected 5; actual 5; arguments: --size 10 --rounds 1 --query 1
  - Case 4: expected 8; actual 8; arguments: --size 12 --rounds 11 --query 5
  - Case 5: expected 9; actual 9; arguments: --size 23 --rounds 0 --query 9
  - Case 6: expected 2449; actual 2449
  - Case 7: expected 6; actual 6; arguments: --size 18446744073709551557 --rounds 18446744073709551549 --query 18446744073709551555
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 6, 3, 5, 8, 9, 2449, 6.
  - Case 1: expected 6; actual 6; arguments: --size 10 --rounds 1 --query 8
  - Case 2: expected 3; actual 3; arguments: --size 10 --rounds 1 --query 4
  - Case 3: expected 5; actual 5; arguments: --size 10 --rounds 1 --query 1
  - Case 4: expected 8; actual 8; arguments: --size 12 --rounds 11 --query 5
  - Case 5: expected 9; actual 9; arguments: --size 23 --rounds 0 --query 9
  - Case 6: expected 2449; actual 2449
  - Case 7: expected 6; actual 6; arguments: --size 18446744073709551557 --rounds 18446744073709551549 --query 18446744073709551555
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 6, 3, 5, 8, 9, 2449, 6.
  - Case 1: expected 6; actual 6; arguments: --size 10 --rounds 1 --query 8
  - Case 2: expected 3; actual 3; arguments: --size 10 --rounds 1 --query 4
  - Case 3: expected 5; actual 5; arguments: --size 10 --rounds 1 --query 1
  - Case 4: expected 8; actual 8; arguments: --size 12 --rounds 11 --query 5
  - Case 5: expected 9; actual 9; arguments: --size 23 --rounds 0 --query 9
  - Case 6: expected 2449; actual 2449
  - Case 7: expected 6; actual 6; arguments: --size 18446744073709551557 --rounds 18446744073709551549 --query 18446744073709551555

## Part 2 — Problem
Find card at position 2020 after many shuffles.

### Proposed solution / implementation approach
Exponentiate affine transform via binary composition and invert modulo large prime.

Compose a full shuffle, then raise the resulting affine map to the repetition count by squaring. The question now gives a final position rather than a starting card, so undo the final offset and multiply by the modular inverse of the scale coefficient. Extended Euclid works for any deck where that coefficient is invertible.

### Expected outcome
After those same operations on ten cards, the card at position 8 is 4.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 4, 1, 3, 8, 9, 16649389371908, 18446744073709551547.
  - Case 1: expected 4; actual 4; arguments: --size 10 --rounds 1 --query 8
  - Case 2: expected 1; actual 1; arguments: --size 10 --rounds 1 --query 4
  - Case 3: expected 3; actual 3; arguments: --size 10 --rounds 1 --query 1
  - Case 4: expected 8; actual 8; arguments: --size 12 --rounds 11 --query 5
  - Case 5: expected 9; actual 9; arguments: --size 23 --rounds 0 --query 9
  - Case 6: expected 16649389371908; actual 16649389371908
  - Case 7: expected 18446744073709551547; actual 18446744073709551547; arguments: --size 18446744073709551557 --rounds 18446744073709551549 --query 18446744073709551555
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 4, 1, 3, 8, 9, 16649389371908, 18446744073709551547.
  - Case 1: expected 4; actual 4; arguments: --size 10 --rounds 1 --query 8
  - Case 2: expected 1; actual 1; arguments: --size 10 --rounds 1 --query 4
  - Case 3: expected 3; actual 3; arguments: --size 10 --rounds 1 --query 1
  - Case 4: expected 8; actual 8; arguments: --size 12 --rounds 11 --query 5
  - Case 5: expected 9; actual 9; arguments: --size 23 --rounds 0 --query 9
  - Case 6: expected 16649389371908; actual 16649389371908
  - Case 7: expected 18446744073709551547; actual 18446744073709551547; arguments: --size 18446744073709551557 --rounds 18446744073709551549 --query 18446744073709551555
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 4, 1, 3, 8, 9, 16649389371908, 18446744073709551547.
  - Case 1: expected 4; actual 4; arguments: --size 10 --rounds 1 --query 8
  - Case 2: expected 1; actual 1; arguments: --size 10 --rounds 1 --query 4
  - Case 3: expected 3; actual 3; arguments: --size 10 --rounds 1 --query 1
  - Case 4: expected 8; actual 8; arguments: --size 12 --rounds 11 --query 5
  - Case 5: expected 9; actual 9; arguments: --size 23 --rounds 0 --query 9
  - Case 6: expected 16649389371908; actual 16649389371908
  - Case 7: expected 18446744073709551547; actual 18446744073709551547; arguments: --size 18446744073709551557 --rounds 18446744073709551549 --query 18446744073709551555

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
