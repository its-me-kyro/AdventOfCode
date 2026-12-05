# 2015 · Day 11: Corporate Policy

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/11

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Santa is replacing an expired password. Rather than starting from scratch, he advances through eight-letter candidates until one matches the workshop’s rules.

## Part 1 — Problem
Find next valid password.

### Proposed solution / implementation approach
Increment base-26 strings, skip i/o/l, and check straight plus two distinct nonoverlapping pairs.

Treat the eight letters as a fixed-width base-26 counter. Increment the final letter, carrying left when a letter wraps from z to a. If the new string contains i, l, or o, raise the leftmost forbidden character by one and reset everything after it to a. This jumps over exactly the candidates that still share the forbidden prefix. For each eligible candidate, scan for a three-character ascending straight and record distinct repeated letters in nonoverlapping pairs. Advance two positions after finding a pair, so one repeated run cannot provide overlapping pairs or count as two distinct letters. Return the first accepted candidate.

### Expected outcome
Starting at abcdefgh gives abcdffaa; starting at ghijklmn gives ghjaabcc. Both inputs were tested in all three implementations.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): abcdffaa, ghjaabcc.
  - Case 1: expected abcdffaa; actual abcdffaa
  - Case 2: expected ghjaabcc; actual ghjaabcc
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): abcdffaa, ghjaabcc.
  - Case 1: expected abcdffaa; actual abcdffaa
  - Case 2: expected ghjaabcc; actual ghjaabcc
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): abcdffaa, ghjaabcc.
  - Case 1: expected abcdffaa; actual abcdffaa
  - Case 2: expected ghjaabcc; actual ghjaabcc

## Part 2 — Problem
Find next valid password after that.

### Proposed solution / implementation approach
Resume from the first result.

Find the first accepted candidate the same way, then use it as the starting point for another search. Start each search by incrementing so that a candidate already satisfying the rules is not returned twice. The prefix jump preserves the order of eligible candidates, and the same checks apply to both answers.

### Expected outcome
Starting at abcdefgh, the second eligible candidate is abcdffbb. Starting at ghijklmn, the second is ghjbbcdd.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): abcdffbb, ghjbbcdd.
  - Case 1: expected abcdffbb; actual abcdffbb
  - Case 2: expected ghjbbcdd; actual ghjbbcdd
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): abcdffbb, ghjbbcdd.
  - Case 1: expected abcdffbb; actual abcdffbb
  - Case 2: expected ghjbbcdd; actual ghjbbcdd
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): abcdffbb, ghjbbcdd.
  - Case 1: expected abcdffbb; actual abcdffbb
  - Case 2: expected ghjbbcdd; actual ghjbbcdd

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
