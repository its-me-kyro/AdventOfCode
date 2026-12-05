# 2022 Day 2 Part 1: Rock Paper Scissors
# Original story: https://adventofcode.com/2022/day/2
# Problem: Score moves from strategy guide.
# Approach: Map shapes to 0–2, compute outcome modulo three and add shape score.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
shape = {"X": 1, "Y": 2, "Z": 3}
win = {("A", "Y"), ("B", "Z"), ("C", "X")}
draw = {("A", "X"), ("B", "Y"), ("C", "Z")}
score = 0
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    a, b = line.split()
    score += shape[b]
    if (a, b) in win:
        score += 6
    elif (a, b) in draw:
        score += 3
print(score)
