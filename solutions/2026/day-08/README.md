# 2026 · Day 08: Word Pass

Release: 26.9

## Original story and official problem
https://adventofcode.com/2026/day/8

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The train stops at a mountain pass. To enter an underground science facility, the Elves need a password generated from a short seed.

## Part 1 — Problem
Extract a password from a growing seed string at a one-based position.

### Proposed solution / implementation approach
Identify the append step using triangular numbers and trace each requested character backward to the seed.

Number the letters from zero internally. Step n appends n letters, so the number of added letters after that step is T(n)=n(n+1)/2. For an index past the seed, subtract the seed length and locate the first triangular number strictly above the result. The offset within that step is the difference from T(n−1). Because the copied range was reversed, an offset of zero came from the last source index, 2n−2. Subtract the offset, then repeat until the index lands inside the seed.

### Expected outcome
The organizer’s example gives dceacbed for the seed abcde, starting at position 60 and reading eight letters. Independently expanded strings also check the first letter and append boundaries.

### Source code
- [Python](part-1/python/solution.py) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [JavaScript](part-1/javascript/solution.js) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [C++](part-1/cpp/solution.cpp) — Project contribution; see contribution credit; Archive credit: @its-me-kyro

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): hello, lecsaltsceltasc, qqqqqqqq, lauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqeqeulauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqauqeulauuneu, abcabcdabcacbcdabdabcabcdabc.
  - Case 1: expected hello; actual hello
  - Case 2: expected lecsaltsceltasc; actual lecsaltsceltasc
  - Case 3: expected qqqqqqqq; actual qqqqqqqq
  - Case 4: expected lauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqeqeulauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqauqeulauuneu; actual lauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqeqeulauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqauqeulauuneu
  - Case 5: expected abcabcdabcacbcdabdabcabcdabc; actual abcabcdabcacbcdabdabcabcdabc
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): hello, lecsaltsceltasc, qqqqqqqq, lauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqeqeulauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqauqeulauuneu, abcabcdabcacbcdabdabcabcdabc.
  - Case 1: expected hello; actual hello
  - Case 2: expected lecsaltsceltasc; actual lecsaltsceltasc
  - Case 3: expected qqqqqqqq; actual qqqqqqqq
  - Case 4: expected lauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqeqeulauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqauqeulauuneu; actual lauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqeqeulauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqauqeulauuneu
  - Case 5: expected abcabcdabcacbcdabdabcabcdabc; actual abcabcdabcacbcdabdabcabcdabc
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): hello, lecsaltsceltasc, qqqqqqqq, lauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqeqeulauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqauqeulauuneu, abcabcdabcacbcdabdabcabcdabc.
  - Case 1: expected hello; actual hello
  - Case 2: expected lecsaltsceltasc; actual lecsaltsceltasc
  - Case 3: expected qqqqqqqq; actual qqqqqqqq
  - Case 4: expected lauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqeqeulauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqauqeulauuneu; actual lauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqeqeulauuneulelauqeulauuneqelauqeulauuuqelauqeulanuqelauqauqeulauuneu
  - Case 5: expected abcabcdabcacbcdabdabcabcdabc; actual abcabcdabcacbcdabdabcabcdabc

## Part 2 — Problem
Extract the password after adding 100 trillion to the starting position.

### Proposed solution / implementation approach
Use the same backward index lookup with integer arithmetic; never construct the full string.

Add 100,000,000,000,000 to the one-based starting position before tracing each character. Building the entire prefix would be impractical. Each backward jump shrinks a large index to about its square root, so only a few jumps are needed. Python inverts the triangular formula with an integer square root; JavaScript and C++ find the boundary by binary search. No floating-point rounding or huge expanded string is needed.

### Expected outcome
For a custom check, any eight-letter segment generated from the uniform seed qqq is qqqqqqqq, even after the position shift. Nonuniform seeds and positions at very large append boundaries are also tested.

### Source code
- [Python](part-2/python/solution.py) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [JavaScript](part-2/javascript/solution.js) — Project contribution; see contribution credit; Archive credit: @its-me-kyro
- [C++](part-2/cpp/solution.cpp) — Project contribution; see contribution credit; Archive credit: @its-me-kyro

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): qqqqqqqq, umntnmniatiunoumnian, nmfinurofinnmrofionnfinurofinnmrofiunfifionnmrofunonnrofinnmrofi, eedeeegd, erfv.
  - Case 1: expected qqqqqqqq; actual qqqqqqqq
  - Case 2: expected umntnmniatiunoumnian; actual umntnmniatiunoumnian
  - Case 3: expected nmfinurofinnmrofionnfinurofinnmrofiunfifionnmrofunonnrofinnmrofi; actual nmfinurofinnmrofionnfinurofinnmrofiunfifionnmrofunonnrofinnmrofi
  - Case 4: expected eedeeegd; actual eedeeegd
  - Case 5: expected erfv; actual erfv
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): qqqqqqqq, umntnmniatiunoumnian, nmfinurofinnmrofionnfinurofinnmrofiunfifionnmrofunonnrofinnmrofi, eedeeegd, erfv.
  - Case 1: expected qqqqqqqq; actual qqqqqqqq
  - Case 2: expected umntnmniatiunoumnian; actual umntnmniatiunoumnian
  - Case 3: expected nmfinurofinnmrofionnfinurofinnmrofiunfifionnmrofunonnrofinnmrofi; actual nmfinurofinnmrofionnfinurofinnmrofiunfifionnmrofunonnrofinnmrofi
  - Case 4: expected eedeeegd; actual eedeeegd
  - Case 5: expected erfv; actual erfv
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): qqqqqqqq, umntnmniatiunoumnian, nmfinurofinnmrofionnfinurofinnmrofiunfifionnmrofunonnrofinnmrofi, eedeeegd, erfv.
  - Case 1: expected qqqqqqqq; actual qqqqqqqq
  - Case 2: expected umntnmniatiunoumnian; actual umntnmniatiunoumnian
  - Case 3: expected nmfinurofinnmrofionnfinurofinnmrofiunfifionnmrofunonnrofinnmrofi; actual nmfinurofinnmrofionnfinurofinnmrofiunfifionnmrofunonnrofinnmrofi
  - Case 4: expected eedeeegd; actual eedeeegd
  - Case 5: expected erfv; actual erfv

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
