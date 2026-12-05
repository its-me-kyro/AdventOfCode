from pathlib import Path
import re

LIMIT = 10_000


def press(value, button):
    if button == "oct":
        return int(format(value, "o"))
    if button == "bksp":
        return value // 10
    if button.startswith("*"):
        operand = min(LIMIT, int(button[1:]))
        return value * operand
    if button.startswith("/"):
        return value // int(button[1:])
    text = str(value)
    if "->" in button:
        before, after = button.split("->")
        return int(text.replace(before, after))
    return int(text + button)


def solve(text):
    buttons = re.findall(r"\[([^\[\]]+)\]", text)
    seen = bytearray(LIMIT)
    seen[0] = 1
    pending = [0]
    total = 0
    while pending:
        value = pending.pop()
        for button in buttons:
            next_value = press(value, button)
            if next_value < LIMIT and not seen[next_value]:
                seen[next_value] = 1
                total += next_value
                pending.append(next_value)
    return total


if __name__ == "__main__":
    print(solve(Path("input.txt").read_text()))
