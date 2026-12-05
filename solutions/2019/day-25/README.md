# 2019 · Day 25: Cryostasis

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/25

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A small droid explores Santa’s freezing ship and looks for the code to its main airlock. A checkpoint weighs the droid and what it is carrying before allowing it to pass.

## Part 1 — Problem
Pass security checkpoint to obtain code.

### Proposed solution / implementation approach
Explore text adventure with VM snapshots, collect safe items, test inventory subsets at checkpoint.

Run Intcode until it requests a new ASCII command. Explore each newly discovered room using reversible copies of the VM, record exits, and test whether items can safely be taken and dropped. Use the resulting map to collect safe items on one live run and navigate to the security checkpoint. Identify the pressure-floor exit when it rejects an incorrect weight. Try every inventory subset in Gray-code order, changing just one item between attempts, and extract the passcode from the successful response.

### Expected outcome
In a synthetic Intcode adventure, the droid explores separate rooms containing a coin and a mug, skips a hazard, and reaches the checkpoint. Carrying only the mug opens the gate with 521803 in all three tested languages. This is a fixture result, not a personalized puzzle answer.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 931274, 521803, 007159, 412987.
  - Case 1: expected 931274; actual 931274
  - Case 2: expected 521803; actual 521803
  - Case 3: expected 007159; actual 007159
  - Case 4: expected 412987; actual 412987
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 931274, 521803, 007159, 412987.
  - Case 1: expected 931274; actual 931274
  - Case 2: expected 521803; actual 521803
  - Case 3: expected 007159; actual 007159
  - Case 4: expected 412987; actual 412987
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 931274, 521803, 007159, 412987.
  - Case 1: expected 931274; actual 931274
  - Case 2: expected 521803; actual 521803
  - Case 3: expected 007159; actual 007159
  - Case 4: expected 412987; actual 412987

## Part 2 — Problem
Complete event star requirement.

### Proposed solution / implementation approach
No second computational task.

### Expected outcome
Official event completion, not a numeric computation.

### Source code
Not applicable.

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
