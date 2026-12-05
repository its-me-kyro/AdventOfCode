# 2016 · Day 05: How About a Nice Game of Chess?

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/5

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A checkpoint in the Easter Bunny complex uses a puzzle-generated door code. You work out the eight characters by looking for rare patterns in a stream of digests.

## Part 1 — Problem
Derive door password from MD5 hashes.

### Proposed solution / implementation approach
Iterate indices, accept digest prefix 00000 and collect sixth hex characters.

Read the supplied example or personal puzzle identifier from input.txt. Examine candidates starting at zero in order. The first 20 digest bits must all be zero; append the next hexadecimal digit for each matching digest. After eight matches the collected digits are the code.

### Expected outcome
The official example identifier abc yields 18f47a30 with the full eight-character search.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 18f47a30.
  - Case 1: expected 18f47a30; actual 18f47a30
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 18f47a30.
  - Case 1: expected 18f47a30; actual 18f47a30
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 18f47a30.
  - Case 1: expected 18f47a30; actual 18f47a30

## Part 2 — Problem
Fill password positions specified by the sixth character.

### Proposed solution / implementation approach
Accept positions 0–7 once and take seventh character as value.

Use the qualifying digest's sixth hexadecimal digit as a position and its seventh as the character for that position. Discard positions outside 0–7 and do not overwrite already filled entries. Stop only when each of the eight positions is filled.

### Expected outcome
On the same public example identifier, the positional search yields 05ace8e3.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 05ace8e3.
  - Case 1: expected 05ace8e3; actual 05ace8e3
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 05ace8e3.
  - Case 1: expected 05ace8e3; actual 05ace8e3
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 05ace8e3.
  - Case 1: expected 05ace8e3; actual 05ace8e3

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
