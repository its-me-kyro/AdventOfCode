# 2017 · Day 04: High-Entropy Passphrases

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/4

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The computer system upgrades its account passphrase policies. Evaluate each example phrase against the two increasingly strict rules.

## Part 1 — Problem
Count passphrases with no duplicate words.

### Proposed solution / implementation approach
Compare list length to set size.

Read one phrase per nonempty line and split it into words. Insert exact words into a set. If an insertion repeats a key, that phrase fails; sum the phrases whose keys are all distinct.

### Expected outcome
The public three-line duplicate-word example has two valid phrases.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 2, 5, 3.
  - Case 1: expected 2; actual 2
  - Case 2: expected 5; actual 5
  - Case 3: expected 3; actual 3
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 2, 5, 3.
  - Case 1: expected 2; actual 2
  - Case 2: expected 5; actual 5
  - Case 3: expected 3; actual 3
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 2, 5, 3.
  - Case 1: expected 2; actual 2
  - Case 2: expected 5; actual 5
  - Case 3: expected 3; actual 3

## Part 2 — Problem
Reject anagram duplicates.

### Proposed solution / implementation approach
Canonicalize each word by sorted letters before set comparison.

Sort the letters of each word to build a canonical key that preserves letter counts. Anagrams have identical keys, so the same duplicate check rejects both repeated words and different anagram spellings.

### Expected outcome
The public five-line anagram example has three valid phrases.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 2, 3, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 3; actual 3
  - Case 3: expected 2; actual 2
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 2, 3, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 3; actual 3
  - Case 3: expected 2; actual 2
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 2, 3, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 3; actual 3
  - Case 3: expected 2; actual 2

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
