# 2019 Day 1 Part 1: The Tyranny of the Rocket Equation
# Original story: https://adventofcode.com/2019/day/1
# Problem: Sum fuel per module mass.
# Approach: Compute floor(m/3)-2 for each mass.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
def fuel(mass: int) -> int:
    return mass // 3 - 2
print(sum(fuel(int(line)) for line in Path("input.txt").read_text().splitlines() if line.strip()))
