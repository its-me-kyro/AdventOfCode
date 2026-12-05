# 2019 Day 1 Part 2: The Tyranny of the Rocket Equation
# Original story: https://adventofcode.com/2019/day/1
# Problem: Include fuel's own fuel.
# Approach: Repeat formula until nonpositive and accumulate positive values.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
def total(mass: int) -> int:
    got = 0
    while True:
        mass = mass // 3 - 2
        if mass <= 0:
            return got
        got += mass
print(sum(total(int(line)) for line in Path("input.txt").read_text().splitlines() if line.strip()))
