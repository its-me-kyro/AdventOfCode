# 2026 Day 8 Part 2: Word Pass
# Original story: https://adventofcode.com/2026/day/8
# Problem: Extract the password after adding 100 trillion to the starting position.
# Approach: Use the same backward index lookup with integer arithmetic; never construct the full string.
# Provenance: Project contribution; see contribution credit
# Contribution credit: @its-me-kyro
# Version: 26.9

from math import isqrt
from pathlib import Path
import sys

SHIFT = 100000000000000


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
