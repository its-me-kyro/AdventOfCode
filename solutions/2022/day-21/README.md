# 2022 · Day 21: Monkey Math

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/21

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Each monkey contributes a number or a calculation involving two other monkeys. The second challenge asks what number you must supply so the two sides of the final calculation agree.

## Part 1 — Problem
Evaluate root expression.

### Proposed solution / implementation approach
Memoized expression DAG evaluation.

Model the named expressions as a dependency graph. Evaluate the requested operands recursively and cache each result. Apply the operator after evaluating both operands; the intended puzzle calculations use exact integers.

### Expected outcome
Evaluating the published monkey graph with its original values yields 152.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 152, 6, 9007199254740987.
  - Case 1: expected 152; actual 152
  - Case 2: expected 6; actual 6
  - Case 3: expected 9007199254740987; actual 9007199254740987
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 152, 6, 9007199254740987.
  - Case 1: expected 152; actual 152
  - Case 2: expected 6; actual 6
  - Case 3: expected 9007199254740987; actual 9007199254740987
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 152, 6, 9007199254740987.
  - Case 1: expected 152; actual 152
  - Case 2: expected 6; actual 6
  - Case 3: expected 9007199254740987; actual 9007199254740987

## Part 2 — Problem
Solve humn so root children are equal.

### Proposed solution / implementation approach
Use symbolic linear/rational equations or invert operations along unique unknown path, verify equality.

Treat root as an equality. Evaluate its constant side, then walk down the one branch depending on humn. Undo one operation at a time, distinguishing whether the unknown is the left or right operand. Once humn is isolated, evaluate the original two sides with that integer and verify equality.

### Expected outcome
Replacing the original human number with 301 balances the two sides of that graph.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 301, 6, 9007199254741015.
  - Case 1: expected 301; actual 301
  - Case 2: expected 6; actual 6
  - Case 3: expected 9007199254741015; actual 9007199254741015
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 301, 6, 9007199254741015.
  - Case 1: expected 301; actual 301
  - Case 2: expected 6; actual 6
  - Case 3: expected 9007199254741015; actual 9007199254741015
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 301, 6, 9007199254741015.
  - Case 1: expected 301; actual 301
  - Case 2: expected 6; actual 6
  - Case 3: expected 9007199254741015; actual 9007199254741015

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
