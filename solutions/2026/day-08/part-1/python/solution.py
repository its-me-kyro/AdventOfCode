# 2026 Day 8 Part 1: Word Pass
# Original story: https://adventofcode.com/2026/day/8
# Problem: Extract a password from a growing seed string at a one-based position.
# Approach: Identify the append step using triangular numbers and trace each requested character backward to the seed.
# Provenance: Project contribution; see contribution credit
# Contribution credit: @its-me-kyro
# Version: 26.9

from math import isqrt
from pathlib import Path
import sys

SHIFT = 0


def password(seed, start, length):
    if not seed or start < 1 or length < 0:
        raise ValueError("Expected a nonempty seed, positive start, and nonnegative length")
    size = len(seed)

    def letter_at(index):
        while index >= size:
            extra = index - size
            # Step n owns extra indices T(n-1) through T(n)-1.
            n = (isqrt(8 * extra + 1) + 1) // 2
            offset = extra - n * (n - 1) // 2
            index = 2 * (n - 1) - offset
        return seed[index]

    return "".join(letter_at(i) for i in range(start - 1, start - 1 + length))


def solve(text):
    fields = dict(line.split(":", 1) for line in text.splitlines() if line.strip())
    return password(fields["Seed"].strip(), int(fields["Password start"]) + SHIFT,
                    int(fields["Password length"]))


if __name__ == "__main__":
    filename = sys.argv[1] if len(sys.argv) > 1 else "input.txt"
    print(solve(Path(filename).read_text(encoding="utf-8")))
