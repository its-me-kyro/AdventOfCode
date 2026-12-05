# 2019 · Day 02: 1202 Program Alarm

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/2

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The alarm program needs a machine-memory repair. Run its arithmetic instructions, then search for the initial settings that produce a specified result.

## Part 1 — Problem
Run simple Intcode after setting noun and verb.

### Proposed solution / implementation approach
Interpret positional add, multiply and halt.

Set the initial noun and verb as required. The interpreter walks blocks of four cells, dereferencing each operand and destination, until the halt instruction. Read memory address zero.

### Expected outcome
The custom initial-state fixture yields memory[0] = 9.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 9.
  - Case 1: expected 9; actual 9
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 9.
  - Case 1: expected 9; actual 9
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 9.
  - Case 1: expected 9; actual 9

## Part 2 — Problem
Find noun/verb producing target output.

### Proposed solution / implementation approach
Enumerate 0–99 pairs on fresh memory, return 100*noun+verb.

Try each noun and verb on a fresh copy of the program. When address zero reaches the specified target, combine the successful settings as one hundred times noun plus verb.

### Expected outcome
In the padded custom search fixture the encoded noun and verb give 5.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
