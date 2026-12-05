# 2020 Day 18 Part 2: Operation Order
# Original story: https://adventofcode.com/2020/day/18
# Problem: Addition has precedence over multiplication.
# Approach: Parse additions before products or use precedence-aware shunting yard.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
def evaluate(line,advanced):
    tokens=re.findall(r'\d+|[+*()]',line);i=0
    def expr(min_prec=0):
        nonlocal i
        t=tokens[i];i+=1
        if t=='(':
            left=expr();assert tokens[i]==')';i+=1
        else:left=int(t)
        while i<len(tokens) and tokens[i] in ('+','*'):
            op=tokens[i];prec=2 if advanced and op=='+' else 1
            if prec<min_prec:break
            i+=1;right=expr(prec+1);left=left+right if op=='+' else left*right
        return left
    result=expr();assert i==len(tokens);return result
print(sum(evaluate(s,True) for s in text.splitlines()))
