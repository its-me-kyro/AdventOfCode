# 2016 Day 12 Part 1: Leonardo's Monorail
# Original story: https://adventofcode.com/2016/day/12
# Problem: Run assembunny and return register a.
# Approach: Interpret cpy inc dec jnz with register/immediate operands.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

PART = 1
program = [line.split() for line in Path('input.txt').read_text().splitlines() if line.strip()]
registers = dict(a=0, b=0, c=int(PART == 2), d=0)
def value(word):
    return registers[word] if word in registers else int(word)

pc = 0
while 0 <= pc < len(program):
    op, *args = program[pc]
    if op == 'cpy':
        x, y = args
        if y not in registers:
            raise ValueError(f'Unknown destination register {y}')
        registers[y] = value(x)
    elif op == 'inc' or op == 'dec':
        registers[args[0]] += 1 if op == 'inc' else -1
    elif op == 'jnz':
        x, y = args
        if value(x) != 0:
            pc += value(y)
            continue
    else:
        raise ValueError(f'Unknown instruction {op}')
    pc += 1
print(registers['a'])
