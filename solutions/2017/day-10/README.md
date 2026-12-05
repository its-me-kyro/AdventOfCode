# 2017 · Day 10: Knot Hash

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/10

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The programs need help simulating circular twists, then using the resulting arrangement as a hexadecimal fingerprint.

## Part 1 — Problem
Multiply first two elements after one circular reversal round.

### Proposed solution / implementation approach
Reverse spans modulo 256 while updating position and skip.

Swap mirrored positions in each selected span, wrapping both indices modulo the list size. Advance by the span plus the current skip; increment the skip after each move. Multiply the first two values after one round.

### Expected outcome
With --size 5, the lengths 3,4,1,5 yield 12.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 12, 61710, 0.
  - Case 1: expected 12; actual 12; arguments: --size 5
  - Case 2: expected 61710; actual 61710
  - Case 3: expected 0; actual 0; arguments: --size 6
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 12, 61710, 0.
  - Case 1: expected 12; actual 12; arguments: --size 5
  - Case 2: expected 61710; actual 61710
  - Case 3: expected 0; actual 0; arguments: --size 6
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 12, 61710, 0.
  - Case 1: expected 12; actual 12; arguments: --size 5
  - Case 2: expected 61710; actual 61710
  - Case 3: expected 0; actual 0; arguments: --size 6

## Part 2 — Problem
Compute dense knot hash.

### Proposed solution / implementation approach
Append standard suffix to ASCII lengths, perform 64 rounds, XOR blocks of 16 and hex encode.

Read the input bytes, preserving spaces and removing trailing file line endings. Append the five fixed lengths and carry position and skip across all 64 rounds. XOR each block of 16 entries and hex-encode all 16 resulting bytes.

### Expected outcome
An empty input produces a2582a3a0e66e6e86e3812dcb672a272.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): a2582a3a0e66e6e86e3812dcb672a272, 33efeb34ea91902bb2f59c9920caa6cd, 3efbe78a8d82f29979031a4aa0b16a9d, 63960835bcdc130f0b66d7ff4f6a5a8e, d7acf06cf2f987195d29c3f9c2a3530e.
  - Case 1: expected a2582a3a0e66e6e86e3812dcb672a272; actual a2582a3a0e66e6e86e3812dcb672a272
  - Case 2: expected 33efeb34ea91902bb2f59c9920caa6cd; actual 33efeb34ea91902bb2f59c9920caa6cd
  - Case 3: expected 3efbe78a8d82f29979031a4aa0b16a9d; actual 3efbe78a8d82f29979031a4aa0b16a9d
  - Case 4: expected 63960835bcdc130f0b66d7ff4f6a5a8e; actual 63960835bcdc130f0b66d7ff4f6a5a8e
  - Case 5: expected d7acf06cf2f987195d29c3f9c2a3530e; actual d7acf06cf2f987195d29c3f9c2a3530e
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): a2582a3a0e66e6e86e3812dcb672a272, 33efeb34ea91902bb2f59c9920caa6cd, 3efbe78a8d82f29979031a4aa0b16a9d, 63960835bcdc130f0b66d7ff4f6a5a8e, d7acf06cf2f987195d29c3f9c2a3530e.
  - Case 1: expected a2582a3a0e66e6e86e3812dcb672a272; actual a2582a3a0e66e6e86e3812dcb672a272
  - Case 2: expected 33efeb34ea91902bb2f59c9920caa6cd; actual 33efeb34ea91902bb2f59c9920caa6cd
  - Case 3: expected 3efbe78a8d82f29979031a4aa0b16a9d; actual 3efbe78a8d82f29979031a4aa0b16a9d
  - Case 4: expected 63960835bcdc130f0b66d7ff4f6a5a8e; actual 63960835bcdc130f0b66d7ff4f6a5a8e
  - Case 5: expected d7acf06cf2f987195d29c3f9c2a3530e; actual d7acf06cf2f987195d29c3f9c2a3530e
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): a2582a3a0e66e6e86e3812dcb672a272, 33efeb34ea91902bb2f59c9920caa6cd, 3efbe78a8d82f29979031a4aa0b16a9d, 63960835bcdc130f0b66d7ff4f6a5a8e, d7acf06cf2f987195d29c3f9c2a3530e.
  - Case 1: expected a2582a3a0e66e6e86e3812dcb672a272; actual a2582a3a0e66e6e86e3812dcb672a272
  - Case 2: expected 33efeb34ea91902bb2f59c9920caa6cd; actual 33efeb34ea91902bb2f59c9920caa6cd
  - Case 3: expected 3efbe78a8d82f29979031a4aa0b16a9d; actual 3efbe78a8d82f29979031a4aa0b16a9d
  - Case 4: expected 63960835bcdc130f0b66d7ff4f6a5a8e; actual 63960835bcdc130f0b66d7ff4f6a5a8e
  - Case 5: expected d7acf06cf2f987195d29c3f9c2a3530e; actual d7acf06cf2f987195d29c3f9c2a3530e

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
