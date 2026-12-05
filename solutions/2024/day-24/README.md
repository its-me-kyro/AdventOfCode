# 2024 · Day 24: Crossed Wires

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/24

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A crossed-wire logic device has to be evaluated and then repaired so that it can add two binary numbers.

## Part 1 — Problem
Evaluate Boolean circuit output number.

### Proposed solution / implementation approach
Memoized gate evaluation and assemble z bits by numeric suffix.

Store the initial wire values and the one gate that drives each remaining wire. Resolve gate inputs before applying AND, OR, or XOR, and cache each result so downstream gates can reuse it. Use the decimal suffix of every z wire as its bit position, with z00 least significant. Convert to decimal without relying on a fixed-width integer. Undefined inputs and cyclic dependencies are errors rather than silently producing zero.

### Expected outcome
An independently generated 12-bit adder with shuffled gates evaluates to 4119. A separate fixture sets the 100th output bit, checking exact decimal output beyond 64 bits.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 1152921504606846977, 1267650600228229401496703205384, 2, 16, 4119, 35184372088903.
  - Case 1: expected 1152921504606846977; actual 1152921504606846977
  - Case 2: expected 1267650600228229401496703205384; actual 1267650600228229401496703205384
  - Case 3: expected 2; actual 2
  - Case 4: expected 16; actual 16
  - Case 5: expected 4119; actual 4119
  - Case 6: expected 35184372088903; actual 35184372088903
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 1152921504606846977, 1267650600228229401496703205384, 2, 16, 4119, 35184372088903.
  - Case 1: expected 1152921504606846977; actual 1152921504606846977
  - Case 2: expected 1267650600228229401496703205384; actual 1267650600228229401496703205384
  - Case 3: expected 2; actual 2
  - Case 4: expected 16; actual 16
  - Case 5: expected 4119; actual 4119
  - Case 6: expected 35184372088903; actual 35184372088903
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 1152921504606846977, 1267650600228229401496703205384, 2, 16, 4119, 35184372088903.
  - Case 1: expected 1152921504606846977; actual 1152921504606846977
  - Case 2: expected 1267650600228229401496703205384; actual 1267650600228229401496703205384
  - Case 3: expected 2; actual 2
  - Case 4: expected 16; actual 16
  - Case 5: expected 4119; actual 4119
  - Case 6: expected 35184372088903; actual 35184372088903

## Part 2 — Problem
Find four swapped output pairs in ripple-carry adder.

### Proposed solution / implementation approach
Trace expected XOR/AND/OR full-adder structure, search candidate output swaps and validate arithmetic across inputs.

Gate input names did not change: only output labels were exchanged. Index gates by operation and unordered inputs. The first stage is a half adder: XOR produces z00 and AND produces the initial carry. At each remaining bit, x XOR y produces the propagate signal, x AND y produces the generate signal, and the incoming carry and propagate signal feed both XOR (the sum bit) and AND. The latter AND and the generate signal feed OR (the next carry), with the last OR producing the highest z bit. Search these connections while binding output names to themselves or to disjoint pairwise swaps, and reject branches beyond the swap budget. The recovered full-adder chain proves the sum by induction through its carries; separately simulate repaired gates on carry-propagation and varied input vectors. The default requires four pairs and prints the eight affected names sorted and comma-separated. If there is no matching repair of the required size or the wire set is ambiguous, the program stops rather than guessing. This solves the canonical ripple-carry layout assumed by the puzzle, not arbitrary equivalent adder circuits.

### Expected outcome
An independently generated 45-bit adder was corrupted by four known output swaps. Its recovered wire set is fhf,nuq,quj,vwl,xie,z09,z20,z45. Additional generated cases exercise swaps between sum and internal wires, internal-to-internal swaps, and small fixtures with a reduced --swaps setting.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): bzz,z01, xhj,ysb,z03,zed, acs,ccb,oxp,prq,z00,z01,z04,z07, osb,sve,voo,xuq,xyi,z05,z12,zwg, fhf,nuq,quj,vwl,xie,z09,z20,z45.
  - Case 1: expected bzz,z01; actual bzz,z01; arguments: --swaps 1
  - Case 2: expected xhj,ysb,z03,zed; actual xhj,ysb,z03,zed; arguments: --swaps 2
  - Case 3: expected acs,ccb,oxp,prq,z00,z01,z04,z07; actual acs,ccb,oxp,prq,z00,z01,z04,z07
  - Case 4: expected osb,sve,voo,xuq,xyi,z05,z12,zwg; actual osb,sve,voo,xuq,xyi,z05,z12,zwg
  - Case 5: expected fhf,nuq,quj,vwl,xie,z09,z20,z45; actual fhf,nuq,quj,vwl,xie,z09,z20,z45
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): bzz,z01, xhj,ysb,z03,zed, acs,ccb,oxp,prq,z00,z01,z04,z07, osb,sve,voo,xuq,xyi,z05,z12,zwg, fhf,nuq,quj,vwl,xie,z09,z20,z45.
  - Case 1: expected bzz,z01; actual bzz,z01; arguments: --swaps 1
  - Case 2: expected xhj,ysb,z03,zed; actual xhj,ysb,z03,zed; arguments: --swaps 2
  - Case 3: expected acs,ccb,oxp,prq,z00,z01,z04,z07; actual acs,ccb,oxp,prq,z00,z01,z04,z07
  - Case 4: expected osb,sve,voo,xuq,xyi,z05,z12,zwg; actual osb,sve,voo,xuq,xyi,z05,z12,zwg
  - Case 5: expected fhf,nuq,quj,vwl,xie,z09,z20,z45; actual fhf,nuq,quj,vwl,xie,z09,z20,z45
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): bzz,z01, xhj,ysb,z03,zed, acs,ccb,oxp,prq,z00,z01,z04,z07, osb,sve,voo,xuq,xyi,z05,z12,zwg, fhf,nuq,quj,vwl,xie,z09,z20,z45.
  - Case 1: expected bzz,z01; actual bzz,z01; arguments: --swaps 1
  - Case 2: expected xhj,ysb,z03,zed; actual xhj,ysb,z03,zed; arguments: --swaps 2
  - Case 3: expected acs,ccb,oxp,prq,z00,z01,z04,z07; actual acs,ccb,oxp,prq,z00,z01,z04,z07
  - Case 4: expected osb,sve,voo,xuq,xyi,z05,z12,zwg; actual osb,sve,voo,xuq,xyi,z05,z12,zwg
  - Case 5: expected fhf,nuq,quj,vwl,xie,z09,z20,z45; actual fhf,nuq,quj,vwl,xie,z09,z20,z45

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
