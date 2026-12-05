# 2015 · Day 05: Doesn't He Have Intern-Elves For This?

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/5

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Santa has a list of strings to sort into two groups. The same strings get classified a second time after the rules change.

## Part 1 — Problem
Count strings meeting vowel, double-letter and forbidden-pair rules.

### Proposed solution / implementation approach
Count vowels, scan adjacent pairs, reject ab cd pq xy.

Check each string separately. Count the letters a, e, i, o, and u, look for neighboring copies of the same letter, and reject a string that contains ab, cd, pq, or xy. Count it only if it has at least three vowels, an adjacent double, and no forbidden pair. The checks are independent, so characters used by one condition can also count toward another.

### Expected outcome
The five published test strings contain 2 qualifying strings; ugknbfddgicrmopn and aaa pass.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2

## Part 2 — Problem
Count strings with a repeated nonoverlapping pair and a letter repeated with one gap.

### Proposed solution / implementation approach
Track earliest pair indices and test s[i]==s[i+2].

Remember the first position of each adjacent pair. If the same pair occurs at least two positions later, those occurrences do not overlap. Keeping the earliest position matters: the first two occurrences of aa in aaaa overlap, but the first and third do not. Separately, compare each letter to the letter two positions later. A string qualifies only if both checks succeed.

### Expected outcome
The custom list aaa, aaaa, xyxy, aabcdefgaa, xax contains 2 qualifying strings: aaaa and xyxy.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
