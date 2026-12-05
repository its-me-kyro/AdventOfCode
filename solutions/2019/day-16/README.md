# 2019 · Day 16: Flawed Frequency Transmission

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/16

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The crew receives a digit signal that is too distorted to use directly. Repeated transformations recover a readable prefix, and a longer transmission hides its message far from the start.

## Part 1 — Problem
Find first eight digits after 100 phases.

### Proposed solution / implementation approach
Compute repeated-pattern dot products using prefix sums and absolute last digit.

For each output digit, add the corresponding positive runs of the repeated pattern and subtract the negative runs, skipping zero runs. Prefix sums make each run contribution a difference of two previously computed totals. Store only the last decimal digit of the absolute result.

### Expected outcome
Starting with 12345678, four phases give 01029498.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 01029498, 24176176.
  - Case 1: expected 01029498; actual 01029498; arguments: --phases 4
  - Case 2: expected 24176176; actual 24176176
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 01029498, 24176176.
  - Case 1: expected 01029498; actual 01029498; arguments: --phases 4
  - Case 2: expected 24176176; actual 24176176
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 01029498, 24176176.
  - Case 1: expected 01029498; actual 01029498; arguments: --phases 4
  - Case 2: expected 24176176; actual 24176176

## Part 2 — Problem
Decode at large repeated-signal offset.

### Proposed solution / implementation approach
When offset lies in second half, use reverse cumulative sums modulo ten for each phase.

The first seven digits give the offset in a 10,000-fold repetition. For an offset in the second half, every relevant output row is a sum of its own suffix, so walk backward with a running total modulo ten and keep only the suffix in memory. An earlier offset uses the exact general prefix-sum calculation instead; this fallback is much more expensive on long inputs.

### Expected outcome
The published signal beginning 0303673 decodes to 84462026 after the full 10,000-fold repetition and 100 phases.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 84462026, 78725270, 74260155, 01550040, 15500405, 50040555.
  - Case 1: expected 84462026; actual 84462026
  - Case 2: expected 78725270; actual 78725270
  - Case 3: expected 74260155; actual 74260155; arguments: --repeat 2 --offset 3 --phases 3
  - Case 4: expected 01550040; actual 01550040; arguments: --repeat 2 --offset 7 --phases 3
  - Case 5: expected 15500405; actual 15500405; arguments: --repeat 2 --offset 8 --phases 3
  - Case 6: expected 50040555; actual 50040555; arguments: --repeat 2 --offset 10 --phases 3
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 84462026, 78725270, 74260155, 01550040, 15500405, 50040555.
  - Case 1: expected 84462026; actual 84462026
  - Case 2: expected 78725270; actual 78725270
  - Case 3: expected 74260155; actual 74260155; arguments: --repeat 2 --offset 3 --phases 3
  - Case 4: expected 01550040; actual 01550040; arguments: --repeat 2 --offset 7 --phases 3
  - Case 5: expected 15500405; actual 15500405; arguments: --repeat 2 --offset 8 --phases 3
  - Case 6: expected 50040555; actual 50040555; arguments: --repeat 2 --offset 10 --phases 3
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 84462026, 78725270, 74260155, 01550040, 15500405, 50040555.
  - Case 1: expected 84462026; actual 84462026
  - Case 2: expected 78725270; actual 78725270
  - Case 3: expected 74260155; actual 74260155; arguments: --repeat 2 --offset 3 --phases 3
  - Case 4: expected 01550040; actual 01550040; arguments: --repeat 2 --offset 7 --phases 3
  - Case 5: expected 15500405; actual 15500405; arguments: --repeat 2 --offset 8 --phases 3
  - Case 6: expected 50040555; actual 50040555; arguments: --repeat 2 --offset 10 --phases 3

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
