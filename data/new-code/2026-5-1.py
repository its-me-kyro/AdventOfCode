from pathlib import Path
import re


def parse_button(token):
    if token == "oct":
        return lambda value: int(format(value, "o"))
    if token == "bksp":
        return lambda value: value // 10
    if match := re.fullmatch(r"([0-9]+)->([0-9]+)", token):
        old, new = match.groups()
        return lambda value: int(str(value).replace(old, new))
    if re.fullmatch(r"\*[0-9]+", token):
        factor = int(token[1:])
        return lambda value: value * factor
    if re.fullmatch(r"/[0-9]+", token) and (divisor := int(token[1:])):
        return lambda value: value // divisor
    if re.fullmatch(r"[0-9]+", token):
        place = 10 ** len(token)
        suffix = int(token)
        return lambda value: value * place + suffix
    raise ValueError(f"Unknown button: {token!r}")


def solve(text):
    buttons = [parse_button(label) for label in re.findall(r"\[([^\[\]]+)\]", text)]
    seen = frontier = {0}
    for _ in range(3):
        frontier = {button(value) for value in frontier for button in buttons} - seen
        seen = seen | frontier
    return sum(seen)


if __name__ == "__main__":
    print(solve(Path("input.txt").read_text()))
