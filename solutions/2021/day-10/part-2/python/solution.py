# 2021 Day 10 Part 2: Syntax Scoring
# Original story: https://adventofcode.com/2021/day/10
# Problem: Find median completion score for incomplete lines.
# Approach: For uncorrupted incomplete stack, fold missing closers with score*5+value.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

PART = 2
OPEN, CLOSE = '([{<', ')]}>'
penalty = (3, 57, 1197, 25137)
corruption = 0
scores = []
for row in Path('input.txt').read_text().splitlines():
    stack = []
    for ch in row.strip():
        if ch in OPEN:
            stack.append(OPEN.index(ch))
        elif ch not in CLOSE:
            raise ValueError('Unexpected character in bracket sequence')
        else:
            i = CLOSE.index(ch)
            if not stack or stack.pop() != i:
                corruption += penalty[i]
                break
    else:
        if stack:
            score = 0
            for i in reversed(stack):
                score = score * 5 + i + 1
            scores.append(score)
if PART == 1:
    print(corruption)
else:
    if not scores:
        raise ValueError('No incomplete lines')
    print(sorted(scores)[len(scores) // 2])
