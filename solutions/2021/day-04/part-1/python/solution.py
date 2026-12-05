# 2021 Day 4 Part 1: Giant Squid
# Original story: https://adventofcode.com/2021/day/4
# Problem: Find score of first winning bingo board.
# Approach: Mark called numbers, detect complete rows/columns, multiply unmarked sum by call.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from pathlib import Path

def solve(text):
    lines = text.strip().splitlines()
    calls = [int(v) for v in lines[0].split(',')]
    values = list(map(int, ' '.join(lines[1:]).split()))
    if not values or len(values) % 25:
        raise ValueError("Expected one or more 5-by-5 boards")
    boards = [values[i:i+25] for i in range(0, len(values), 25)]
    winning_lines = [
        sum(1 << (5*r+c) for c in range(5)) for r in range(5)
    ] + [sum(1 << (5*r+c) for r in range(5)) for c in range(5)]
    marks, won, remaining = [0]*len(boards), [False]*len(boards), len(boards)
    # For a custom simultaneous win, board order breaks the tie.
    for call in calls:
        for i, board in enumerate(boards):
            if won[i]:
                continue
            marks[i] |= sum(1 << j for j, value in enumerate(board) if value == call)
            if any(marks[i] & line == line for line in winning_lines):
                won[i] = True
                remaining -= 1
                if PART == 1 or not remaining:
                    return call * sum(value for j, value in enumerate(board)
                                      if not (marks[i] >> j & 1))
    raise ValueError("No requested winning board after all draws")

print(solve(Path("input.txt").read_text()))
