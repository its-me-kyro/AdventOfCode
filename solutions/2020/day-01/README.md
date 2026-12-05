# 2020 · Day 01: Report Repair

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/1

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Before the holiday trip, the expense report needs an audit. The entries must be checked in combinations that add up to the year 2020.

## Original note from uploaded project
Find two entries that sum to 2020, then three, and multiply them.

## Part 1 — Problem
Find two entries totaling 2020 and multiply.

### Proposed solution / implementation approach
Scan values using complement hash set.

Scan the entries once and store the values already seen. For each new value x, look for 2020 minus x in the set. Since the lookup happens before inserting x, a single entry cannot be used twice.

### Expected outcome
In the six-entry sample, 1721 and 299 add to 2020. Their product is 514579.

### Source code
- [Python](part-1/python/solution.py) — Corrected implementation; original retained in source-original; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Corrected implementation; original retained in source-original; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — Corrected implementation; original retained in source-original; Archive credit: Christmas Code Express Core (initial archive)
- [Java](part-1/java/Solution.java) — Corrected implementation; original retained in source-original; Archive credit: Christmas Code Express Core (initial archive)
- [Rust](part-1/rust/solution.rs) — Corrected implementation; original retained in source-original; Archive credit: Christmas Code Express Core (initial archive)
- [TypeScript](part-1/typescript/solution.ts) — Corrected implementation; original retained in source-original; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 514579, 1020000.
  - Case 1: expected 514579; actual 514579
  - Case 2: expected 1020000; actual 1020000
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 514579, 1020000.
  - Case 1: expected 514579; actual 514579
  - Case 2: expected 1020000; actual 1020000
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 514579, 1020000.
  - Case 1: expected 514579; actual 514579
  - Case 2: expected 1020000; actual 1020000
- Java: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 514579, 1020000.
  - Case 1: expected 514579; actual 514579
  - Case 2: expected 1020000; actual 1020000
- Rust: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 514579, 1020000.
  - Case 1: expected 514579; actual 514579
  - Case 2: expected 1020000; actual 1020000
- TypeScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 514579, 1020000.
  - Case 1: expected 514579; actual 514579
  - Case 2: expected 1020000; actual 1020000

## Part 2 — Problem
Find three entries totaling 2020.

### Proposed solution / implementation approach
Fix one value and run two-sum on remaining values.

Hold one entry fixed, leaving a two-entry target for the remaining suffix. Run the same complement search from that point with a fresh set. This checks distinct positions while avoiding a third nested loop.

### Expected outcome
In the same sample, 979 + 366 + 675 = 2020. Their product is 241861950.

### Source code
- [Python](part-2/python/solution.py) — Corrected implementation; original retained in source-original; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Corrected implementation; original retained in source-original; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 241861950.
  - Case 1: expected 241861950; actual 241861950
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 241861950.
  - Case 1: expected 241861950; actual 241861950
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 241861950.
  - Case 1: expected 241861950; actual 241861950

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
