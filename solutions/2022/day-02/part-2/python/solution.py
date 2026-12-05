# 2022 Day 2 Part 2: Rock Paper Scissors
# Original story: https://adventofcode.com/2022/day/2
# Problem: Second symbol specifies desired outcome.
# Approach: Compute needed shape using opponent plus outcome offset, then score.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
# X lose, Y draw, Z win. Shape points depend on what you must play.
play = {
    ("A", "X"): 3, ("A", "Y"): 1, ("A", "Z"): 2,
    ("B", "X"): 1, ("B", "Y"): 2, ("B", "Z"): 3,
    ("C", "X"): 2, ("C", "Y"): 3, ("C", "Z"): 1,
}
outcome = {"X": 0, "Y": 3, "Z": 6}
score = 0
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    a, b = line.split()
    score += play[(a, b)] + outcome[b]
print(score)
