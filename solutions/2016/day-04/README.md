# 2016 · Day 04: Security Through Obscurity

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/4

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A kiosk inside the facility provides an encrypted directory, but the list mixes real rooms with decoys. Recover a trustworthy directory before looking for a particular storage room.

## Part 1 — Problem
Sum sector IDs of real rooms.

### Proposed solution / implementation approach
Sort letter frequencies descending then alphabetically; compare checksum.

Split each entry into its encrypted name, sector ID, and checksum. Ignore separators, then order the letters by descending count with alphabetical tie-breaking. The checksum is the first five letters in that order. Sum the sector IDs of entries whose checksums match; decoy entries never enter the total.

### Expected outcome
The official four-room example has three real rooms whose sector IDs sum to 1514.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1514, 12.
  - Case 1: expected 1514; actual 1514
  - Case 2: expected 12; actual 12
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1514, 12.
  - Case 1: expected 1514; actual 1514
  - Case 2: expected 12; actual 12
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1514, 12.
  - Case 1: expected 1514; actual 1514
  - Case 2: expected 12; actual 12

## Part 2 — Problem
Find North Pole storage sector.

### Proposed solution / implementation approach
Caesar-shift letters by sector ID modulo 26 and search decrypted names.

Apply the same checksum filter before attempting any decryption. For a real room, shift each letter forward by the sector ID modulo 26 and turn each dash into a space. The shift wraps around after z. Compare the entire decrypted name with the target so similarly named rooms are not mistaken for it.

### Expected outcome
A custom directory with decoys and one real target room reports sector 343.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 343, 52.
  - Case 1: expected 343; actual 343
  - Case 2: expected 52; actual 52
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 343, 52.
  - Case 1: expected 343; actual 343
  - Case 2: expected 52; actual 52
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 343, 52.
  - Case 1: expected 343; actual 343
  - Case 2: expected 52; actual 52

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
