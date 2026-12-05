# 2017 · Day 07: Recursive Circus

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/7

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Programs hold one another aloft in a recursive tower. Find the program at the base and deduce which single program has the wrong own weight.

## Part 1 — Problem
Identify root of weighted tree.

### Proposed solution / implementation approach
Subtract all children from set of node names.

Collect every program name and every name listed as a child. Only the unreferenced name can be the root. Verify that the relationships make one connected tree.

### Expected outcome
The root of the public tower example is tknk.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): tknk, root, root, solo.
  - Case 1: expected tknk; actual tknk
  - Case 2: expected root; actual root
  - Case 3: expected root; actual root
  - Case 4: expected solo; actual solo
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): tknk, root, root, solo.
  - Case 1: expected tknk; actual tknk
  - Case 2: expected root; actual root
  - Case 3: expected root; actual root
  - Case 4: expected solo; actual solo
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): tknk, root, root, solo.
  - Case 1: expected tknk; actual tknk
  - Case 2: expected root; actual root
  - Case 3: expected root; actual root
  - Case 4: expected solo; actual solo

## Part 2 — Problem
Find corrected weight of unbalanced node.

### Proposed solution / implementation approach
Postorder subtree sums; descend into odd-weight child and adjust its own weight.

Compute subtree totals and counts of imbalanced nodes bottom-up. For any corrected node, sibling subtrees off its path must already be balanced, and each branching ancestor must demand the same change. Descend with that required change and accept only one originally balanced candidate subtree. This resolves a two-child branch when another ancestor breaks the tie, and rejects genuinely ambiguous inputs.

### Expected outcome
In the same public tower, the unique corrected own weight is 60.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 60, 5, 7.
  - Case 1: expected 60; actual 60
  - Case 2: expected 5; actual 5
  - Case 3: expected 7; actual 7
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 60, 5, 7.
  - Case 1: expected 60; actual 60
  - Case 2: expected 5; actual 5
  - Case 3: expected 7; actual 7
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 60, 5, 7.
  - Case 1: expected 60; actual 60
  - Case 2: expected 5; actual 5
  - Case 3: expected 7; actual 7

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
