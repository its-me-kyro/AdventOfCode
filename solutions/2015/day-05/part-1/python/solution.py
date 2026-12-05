# 2015 Day 5 Part 1: Doesn't He Have Intern-Elves For This?
# Original story: https://adventofcode.com/2015/day/5
# Problem: Count strings meeting vowel, double-letter and forbidden-pair rules.
# Approach: Count vowels, scan adjacent pairs, reject ab cd pq xy.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

PART = 1

def is_nice(text):
    pairs = zip(text, text[1:])
    if PART == 1:
        return (sum(c in "aeiou" for c in text) >= 3
                and any(a == b for a, b in pairs)
                and all(pair not in text for pair in ("ab", "cd", "pq", "xy")))
    # Keep the earliest index: replacing it with an overlapping occurrence
    # would miss a later non-overlapping pair, for example in "aaaa".
    first = {}
    repeated = False
    for index, (a, b) in enumerate(pairs):
        previous = first.setdefault(a + b, index)
        repeated |= index - previous >= 2
    return repeated and any(a == b for a, b in zip(text, text[2:]))

print(sum(is_nice(text) for text in Path("input.txt").read_text().splitlines()))
