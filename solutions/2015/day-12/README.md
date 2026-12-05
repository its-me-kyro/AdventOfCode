# 2015 · Day 12: JSAbacusFramework.io

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/12

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The accounting records have arrived as nested data rather than a spreadsheet. You must total the numeric entries without confusing names or annotations with amounts.

## Part 1 — Problem
Sum every number in JSON.

### Proposed solution / implementation approach
Parse JSON and recursively sum numeric leaves.

Parse the document as JSON and walk its tree. A number contributes its value; an array contributes the sum of its elements; an object contributes the sum of its values, not its keys. Strings, booleans, and null contribute zero. Negative numbers subtract from the total, and empty containers contribute zero. The C++ implementation uses a small parser for the puzzle’s integer-valued input rather than relying on an external JSON library.

### Expected outcome
The document [1, {"c": "red", "b": 2}, 3] sums to 6. The document {"a": [-1, 1]} sums to 0.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 6, 5, 0.
  - Case 1: expected 6; actual 6
  - Case 2: expected 5; actual 5
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 6, 5, 0.
  - Case 1: expected 6; actual 6
  - Case 2: expected 5; actual 5
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 6, 5, 0.
  - Case 1: expected 6; actual 6
  - Case 2: expected 5; actual 5
  - Case 3: expected 0; actual 0

## Part 2 — Problem
Ignore any object containing a value red.

### Proposed solution / implementation approach
Return zero for such dictionaries; still traverse arrays.

Keep the same recursive traversal except when processing an object. If any immediate property value is the exact string red, discard the entire object and all of its descendants. A property named red does not trigger the rule. Neither does a red string inside an array, nor a red value in a nested object beyond discarding that nested object. Check the direct values rather than searching the raw source, so escaped strings are interpreted correctly.

### Expected outcome
The first document instead sums to 4 because the middle object is excluded. A separate fixture confirms that a red object key and a red array element do not cause exclusion.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 4, -1, 0.
  - Case 1: expected 4; actual 4
  - Case 2: expected -1; actual -1
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 4, -1, 0.
  - Case 1: expected 4; actual 4
  - Case 2: expected -1; actual -1
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 4, -1, 0.
  - Case 1: expected 4; actual 4
  - Case 2: expected -1; actual -1
  - Case 3: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
