# 2019 · Day 23: Category Six

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/23

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The ship needs its communications restored, so you simulate a group of Intcode computers that exchange packets through an offline model. A special recipient changes the way traffic behaves when all machines are waiting.

## Part 1 — Problem
Find first packet sent to address 255.

### Proposed solution / implementation approach
Schedule 50 resumable VMs and deliver output triples to queues.

Give every simulated computer its own address, VM state, and FIFO input queue. Run the machines in rotation. Buffer outputs until all three values form a packet, then route its data values to the destination queue. Stop at the first packet addressed to 255 and report its Y value.

### Expected outcome
In a custom program with all fifty nodes, each sends its address plus ten. The first packet to address 255 has Y=10.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 10, 42, 5, 81.
  - Case 1: expected 10; actual 10
  - Case 2: expected 42; actual 42; arguments: --nodes 2
  - Case 3: expected 5; actual 5; arguments: --nodes 1
  - Case 4: expected 81; actual 81; arguments: --nodes 1
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 10, 42, 5, 81.
  - Case 1: expected 10; actual 10
  - Case 2: expected 42; actual 42; arguments: --nodes 2
  - Case 3: expected 5; actual 5; arguments: --nodes 1
  - Case 4: expected 81; actual 81; arguments: --nodes 1
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 10, 42, 5, 81.
  - Case 1: expected 10; actual 10
  - Case 2: expected 42; actual 42; arguments: --nodes 2
  - Case 3: expected 5; actual 5; arguments: --nodes 1
  - Case 4: expected 81; actual 81; arguments: --nodes 1

## Part 2 — Problem
Find repeated NAT y value.

### Proposed solution / implementation approach
Track true network idleness, inject last NAT packet into node zero, compare consecutive injected y values.

Keep the last packet sent to 255. Wait for a full quiet sweep: every machine has reached an empty read, no real input or output was produced, queues are empty, and no partial packet remains. Inject the saved packet into computer zero. Stop only when Y repeats on two consecutive deliveries, not whenever a value was seen before.

### Expected outcome
A one-node custom program causes NAT deliveries with Y values 5, 6, 5, 7, and 7. The answer is 7, not 5.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 59, 42, 7, 81.
  - Case 1: expected 59; actual 59
  - Case 2: expected 42; actual 42; arguments: --nodes 2
  - Case 3: expected 7; actual 7; arguments: --nodes 1
  - Case 4: expected 81; actual 81; arguments: --nodes 1
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 59, 42, 7, 81.
  - Case 1: expected 59; actual 59
  - Case 2: expected 42; actual 42; arguments: --nodes 2
  - Case 3: expected 7; actual 7; arguments: --nodes 1
  - Case 4: expected 81; actual 81; arguments: --nodes 1
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 59, 42, 7, 81.
  - Case 1: expected 59; actual 59
  - Case 2: expected 42; actual 42; arguments: --nodes 2
  - Case 3: expected 7; actual 7; arguments: --nodes 1
  - Case 4: expected 81; actual 81; arguments: --nodes 1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
