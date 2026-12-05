# 2016 · Day 14: One-Time Pad

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/14

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The mission needs fresh communication codes. A stream based on an input word provides candidate keys, but a later digest has to confirm each accepted candidate.

## Part 1 — Problem
Find index of 64th valid key.

### Proposed solution / implementation approach
Cache MD5 strings; test first triplet against matching quintuple within next 1000 hashes.

For each digest remember the first triplet and a bitmask of every digit occurring five times consecutively. A circular buffer stores a digest and the next 1000 candidate features, and sixteen counters track the available confirmations. Check the current first triplet, then slide the window once. The ring avoids both rehashing the future and searching all 1000 entries for every triplet.

### Expected outcome
For the official salt abc, the 64th key is at index 22728.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 22728, 38843.
  - Case 1: expected 22728; actual 22728
  - Case 2: expected 38843; actual 38843; arguments: --rounds 1 --lookahead 100 --keys 3
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 22728, 38843.
  - Case 1: expected 22728; actual 22728
  - Case 2: expected 38843; actual 38843; arguments: --rounds 1 --lookahead 100 --keys 3
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 22728, 38843.
  - Case 1: expected 22728; actual 22728
  - Case 2: expected 38843; actual 38843; arguments: --rounds 1 --lookahead 100 --keys 3

## Part 2 — Problem
Use 2017 total hash rounds.

### Proposed solution / implementation approach
Memoize stretched hashes and keep the same lookahead test.

Repeat the same indexed key search with 2017 total MD5 applications per index. Each later round hashes the prior lowercase hexadecimal representation, not its raw digest bytes. The JavaScript version uses a special single-block transform for this fixed-size text; the ring and ordering are unchanged.

### Expected outcome
For the public salt abc, applying the full stretch gives index 22551.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 22551, 25321.
  - Case 1: expected 22551; actual 22551
  - Case 2: expected 25321; actual 25321; arguments: --rounds 5 --lookahead 100 --keys 3
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 22551, 25321.
  - Case 1: expected 22551; actual 22551
  - Case 2: expected 25321; actual 25321; arguments: --rounds 5 --lookahead 100 --keys 3
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 22551, 25321.
  - Case 1: expected 22551; actual 22551
  - Case 2: expected 25321; actual 25321; arguments: --rounds 5 --lookahead 100 --keys 3

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
