# 2019 · Day 09: Sensor Boost

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/9

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The crew boosts its detector using a more capable computer. The test and sensor modes both rely on flexible addressing and a larger memory space.

## Part 1 — Problem
Run relative-base Intcode with input one.

### Proposed solution / implementation approach
Implement sparse memory, relative mode and base adjustment opcode 9.

Supply mode 1. In relative mode a parameter refers to the current relative base plus its value. Memory cells never assigned a value read as zero, so sparse storage avoids allocating the entire address range.

### Expected outcome
The published large-integer multiplication program emits 1219070632396864.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99, 1219070632396864, 1125899906842624, 1,0, 9007199254740993, 109.
  - Case 1: expected 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99; actual 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99
  - Case 2: expected 1219070632396864; actual 1219070632396864
  - Case 3: expected 1125899906842624; actual 1125899906842624
  - Case 4: expected 1,0; actual 1,0
  - Case 5: expected 9007199254740993; actual 9007199254740993
  - Case 6: expected 109; actual 109
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99, 1219070632396864, 1125899906842624, 1,0, 9007199254740993, 109.
  - Case 1: expected 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99; actual 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99
  - Case 2: expected 1219070632396864; actual 1219070632396864
  - Case 3: expected 1125899906842624; actual 1125899906842624
  - Case 4: expected 1,0; actual 1,0
  - Case 5: expected 9007199254740993; actual 9007199254740993
  - Case 6: expected 109; actual 109
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99, 1219070632396864, 1125899906842624, 1,0, 9007199254740993, 109.
  - Case 1: expected 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99; actual 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99
  - Case 2: expected 1219070632396864; actual 1219070632396864
  - Case 3: expected 1125899906842624; actual 1125899906842624
  - Case 4: expected 1,0; actual 1,0
  - Case 5: expected 9007199254740993; actual 9007199254740993
  - Case 6: expected 109; actual 109

## Part 2 — Problem
Run with input two.

### Proposed solution / implementation approach
Reuse complete VM and collect output.

Supply mode 2 to the same VM. Preserve the relative base and mutable memory while executing every instruction. The puzzle produces one answer, and comma-separated display preserves multi-output VM examples without discarding results.

### Expected outcome
With mode 2, a custom program writes that input at a relative sparse address and emits 2,0 (the second address was never written).

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99, 1219070632396864, 1125899906842624, 2,0, 9007199254740993, 109.
  - Case 1: expected 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99; actual 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99
  - Case 2: expected 1219070632396864; actual 1219070632396864
  - Case 3: expected 1125899906842624; actual 1125899906842624
  - Case 4: expected 2,0; actual 2,0
  - Case 5: expected 9007199254740993; actual 9007199254740993
  - Case 6: expected 109; actual 109
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99, 1219070632396864, 1125899906842624, 2,0, 9007199254740993, 109.
  - Case 1: expected 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99; actual 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99
  - Case 2: expected 1219070632396864; actual 1219070632396864
  - Case 3: expected 1125899906842624; actual 1125899906842624
  - Case 4: expected 2,0; actual 2,0
  - Case 5: expected 9007199254740993; actual 9007199254740993
  - Case 6: expected 109; actual 109
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99, 1219070632396864, 1125899906842624, 2,0, 9007199254740993, 109.
  - Case 1: expected 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99; actual 109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99
  - Case 2: expected 1219070632396864; actual 1219070632396864
  - Case 3: expected 1125899906842624; actual 1125899906842624
  - Case 4: expected 2,0; actual 2,0
  - Case 5: expected 9007199254740993; actual 9007199254740993
  - Case 6: expected 109; actual 109

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
