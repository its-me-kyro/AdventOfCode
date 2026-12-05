# 2020 · Day 21: Allergen Assessment

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/21

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A collection of recipes lists ingredients and the allergens known to appear in each food. Use the shared ingredient lists to infer which ingredients can be ruled out and which carry each allergen.

## Part 1 — Problem
Count safe ingredient occurrences.

### Proposed solution / implementation approach
Intersect ingredient sets across foods naming each allergen; exclude union of candidates.

For each allergen, intersect the ingredient sets of foods that list it. Under the puzzle's consistent mapping, this gives the ingredients that could contain that allergen. Count every occurrence of ingredients outside the union of these candidate sets.

### Expected outcome
The four-food fixture contains 5 appearances of ingredients that cannot hold any listed allergen.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5

## Part 2 — Problem
Find canonical dangerous ingredient list.

### Proposed solution / implementation approach
Solve unique allergen-to-ingredient matching and sort by allergen.

Find a one-to-one assignment between allergens and their remaining ingredient candidates. Starting with the fewest candidates can reduce the search. Sort the allergens by name and print their assigned ingredients in that order, separated by commas.

### Expected outcome
The same fixture's list, ordered by allergen name, is mxmxvkd,sqjhc,fvjkl.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): mxmxvkd,sqjhc,fvjkl.
  - Case 1: expected mxmxvkd,sqjhc,fvjkl; actual mxmxvkd,sqjhc,fvjkl
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): mxmxvkd,sqjhc,fvjkl.
  - Case 1: expected mxmxvkd,sqjhc,fvjkl; actual mxmxvkd,sqjhc,fvjkl
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): mxmxvkd,sqjhc,fvjkl.
  - Case 1: expected mxmxvkd,sqjhc,fvjkl; actual mxmxvkd,sqjhc,fvjkl

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
