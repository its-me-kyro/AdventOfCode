# 2023 Day 1 Part 2: Trebuchet?!
# Original story: https://adventofcode.com/2023/day/1
# Problem: Include spelled-out digits and overlapping matches.
# Approach: Scan every character position for digit or word starts, then take endpoints.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
words = {
    "one": "1", "two": "2", "three": "3", "four": "4", "five": "5",
    "six": "6", "seven": "7", "eight": "8", "nine": "9",
}
def value(line: str) -> int:
    found = []
    for i, ch in enumerate(line):
        if ch.isdigit():
            found.append(ch)
            continue
        for word, digit in words.items():
            if line.startswith(word, i):
                found.append(digit)
                break
    return int(found[0] + found[-1])
print(sum(value(line) for line in Path("input.txt").read_text().splitlines() if line.strip()))
