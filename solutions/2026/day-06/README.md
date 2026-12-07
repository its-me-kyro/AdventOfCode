# 2026 · Day 06: Obscured Airfield

Release: 26.8

## Original story and official problem
https://adventofcode.com/2026/day/6

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Storms have closed an airfield the train passes. Its staff need help untangling the wires for their new runway lighting grid.

## Part 1 — Problem
Find the ID of the central light in a square grid described by wire connections.

### Proposed solution / implementation approach
Find the four degree-two corners and use multi-source breadth-first search. The center is the only vertex farthest from its nearest corner.

Read each wire in both directions and store neighbors in sets. A corner has exactly two neighbors. Start one breadth-first search from all four corners at once, assigning each light its distance to its nearest corner. For a light at (x,y) in a square with side m+1, that distance is min(x,m−x) + min(y,m−y). Both terms reach their unique maximum in the middle of an odd-sized square. Return the one light in the last BFS layer. Time and space are linear in the size of the wiring graph.

### Expected outcome
The organizer’s 3-by-3 example has light 6 in the center. Independently generated grids also verify that wire order and repeated entries do not matter.

### Source code
- [Python](part-1/python/solution.py) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [JavaScript](part-1/javascript/solution.js) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [C++](part-1/cpp/solution.cpp) — Project contribution; see contribution credit; Archive credit: @its-me-kyro

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 6, 9, 7, 611, 9007199254740996, 6.
  - Case 1: expected 6; actual 6
  - Case 2: expected 9; actual 9
  - Case 3: expected 7; actual 7
  - Case 4: expected 611; actual 611
  - Case 5: expected 9007199254740996; actual 9007199254740996
  - Case 6: expected 6; actual 6
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 6, 9, 7, 611, 9007199254740996, 6.
  - Case 1: expected 6; actual 6
  - Case 2: expected 9; actual 9
  - Case 3: expected 7; actual 7
  - Case 4: expected 611; actual 611
  - Case 5: expected 9007199254740996; actual 9007199254740996
  - Case 6: expected 6; actual 6
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 6, 9, 7, 611, 9007199254740996, 6.
  - Case 1: expected 6; actual 6
  - Case 2: expected 9; actual 9
  - Case 3: expected 7; actual 7
  - Case 4: expected 611; actual 611
  - Case 5: expected 9007199254740996; actual 9007199254740996
  - Case 6: expected 6; actual 6

## Part 2 — Problem
Use the known positions of lights 1, 2 and 3 to find the coordinates of light 2026.

### Proposed solution / implementation approach
Use distances from two neighboring corners to assign local grid coordinates. Test the eight orientations and translate to match the known positions.

Use two adjacent corners as (0,0) and (m,0), where m is the side length minus one. The wire distances a and b from those corners satisfy a = x+y and b = m−x+y, so x = (a−b+m)/2 and y = a−x. There are eight choices for which way the axes point: keep or exchange x and y, and choose a sign for each. Translate each candidate so light 1 matches its reference position. Discard candidates that disagree with either of the other two references, then apply the remaining mapping to light 2026. The program prints its coordinates with a comma between them. Two BFS runs give linear time and space.

### Expected outcome
A generated 51-by-51 layout with the puzzle’s three reference coordinates places light 2026 at (35, 40), so the program prints 35,40. This is a custom test, not the organizer’s sample or a personalized answer.

### Source code
- [Python](part-2/python/solution.py) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [JavaScript](part-2/javascript/solution.js) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [C++](part-2/cpp/solution.cpp) — Project contribution; see contribution credit; Archive credit: @its-me-kyro

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 14,-14, 14,-8, 22,-14, 22,-8, 15,-15, 15,-7, 21,-15, 21,-7, 35,40.
  - Case 1: expected 14,-14; actual 14,-14; arguments: 21 3:18:-13 10:15:-12 7:17:-11
  - Case 2: expected 14,-8; actual 14,-8; arguments: 21 3:18:-9 10:15:-10 7:17:-11
  - Case 3: expected 22,-14; actual 22,-14; arguments: 21 3:18:-13 10:21:-12 7:19:-11
  - Case 4: expected 22,-8; actual 22,-8; arguments: 21 3:18:-9 10:21:-10 7:19:-11
  - Case 5: expected 15,-15; actual 15,-15; arguments: 21 3:16:-11 10:17:-14 7:18:-12
  - Case 6: expected 15,-7; actual 15,-7; arguments: 21 3:16:-11 10:17:-8 7:18:-10
  - Case 7: expected 21,-15; actual 21,-15; arguments: 21 3:20:-11 10:19:-14 7:18:-12
  - Case 8: expected 21,-7; actual 21,-7; arguments: 21 3:20:-11 10:19:-8 7:18:-10
  - Case 9: expected 35,40; actual 35,40
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 14,-14, 14,-8, 22,-14, 22,-8, 15,-15, 15,-7, 21,-15, 21,-7, 35,40.
  - Case 1: expected 14,-14; actual 14,-14; arguments: 21 3:18:-13 10:15:-12 7:17:-11
  - Case 2: expected 14,-8; actual 14,-8; arguments: 21 3:18:-9 10:15:-10 7:17:-11
  - Case 3: expected 22,-14; actual 22,-14; arguments: 21 3:18:-13 10:21:-12 7:19:-11
  - Case 4: expected 22,-8; actual 22,-8; arguments: 21 3:18:-9 10:21:-10 7:19:-11
  - Case 5: expected 15,-15; actual 15,-15; arguments: 21 3:16:-11 10:17:-14 7:18:-12
  - Case 6: expected 15,-7; actual 15,-7; arguments: 21 3:16:-11 10:17:-8 7:18:-10
  - Case 7: expected 21,-15; actual 21,-15; arguments: 21 3:20:-11 10:19:-14 7:18:-12
  - Case 8: expected 21,-7; actual 21,-7; arguments: 21 3:20:-11 10:19:-8 7:18:-10
  - Case 9: expected 35,40; actual 35,40
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 14,-14, 14,-8, 22,-14, 22,-8, 15,-15, 15,-7, 21,-15, 21,-7, 35,40.
  - Case 1: expected 14,-14; actual 14,-14; arguments: 21 3:18:-13 10:15:-12 7:17:-11
  - Case 2: expected 14,-8; actual 14,-8; arguments: 21 3:18:-9 10:15:-10 7:17:-11
  - Case 3: expected 22,-14; actual 22,-14; arguments: 21 3:18:-13 10:21:-12 7:19:-11
  - Case 4: expected 22,-8; actual 22,-8; arguments: 21 3:18:-9 10:21:-10 7:19:-11
  - Case 5: expected 15,-15; actual 15,-15; arguments: 21 3:16:-11 10:17:-14 7:18:-12
  - Case 6: expected 15,-7; actual 15,-7; arguments: 21 3:16:-11 10:17:-8 7:18:-10
  - Case 7: expected 21,-15; actual 21,-15; arguments: 21 3:20:-11 10:19:-14 7:18:-12
  - Case 8: expected 21,-7; actual 21,-7; arguments: 21 3:20:-11 10:19:-8 7:18:-10
  - Case 9: expected 35,40; actual 35,40

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
