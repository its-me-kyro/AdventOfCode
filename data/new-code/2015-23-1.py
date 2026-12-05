from pathlib import Path

program = [line.replace(',', '').split() for line in Path("input.txt").read_text().splitlines() if line.strip()]
registers = {"a": 0, "b": 0}
ip = 0
while 0 <= ip < len(program):
    op, *args = program[ip]
    jump = 1
    if op == "jmp":
        jump = int(args[0])
    else:
        r = args[0]
        if op == "hlf":
            registers[r] //= 2
        elif op == "tpl":
            registers[r] *= 3
        elif op == "inc":
            registers[r] += 1
        elif op == "jie":
            jump = int(args[1]) if registers[r] % 2 == 0 else 1
        elif op == "jio":
            jump = int(args[1]) if registers[r] == 1 else 1
        else:
            raise ValueError(f"unknown opcode: {op}")
    ip += jump
print(registers["b"])
