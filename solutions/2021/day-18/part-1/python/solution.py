# 2021 Day 18 Part 1: Snailfish
# Original story: https://adventofcode.com/2021/day/18
# Problem: Find magnitude of sum of nested pair numbers.
# Approach: Represent leaves with depth; add by increasing depth, repeatedly explode leftmost deep pair then split, reduce magnitude.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import json

PART = 1

def flatten(tree, depth=0):
    if type(tree) is int and tree >= 0:
        return [(tree, depth)]
    if type(tree) is not list or len(tree) != 2:
        raise ValueError('Expected a nonnegative integer or pair')
    return flatten(tree[0], depth+1) + flatten(tree[1], depth+1)

def add(a, b):
    a = [(v,d+1) for v,d in a+b]
    while True:
        for i in range(len(a)-1):
            v,d = a[i]
            w,e = a[i+1]
            if d > 4 and d == e:
                if i:
                    a[i-1] = (a[i-1][0]+v, a[i-1][1])
                if i+2 < len(a):
                    a[i+2] = (a[i+2][0]+w, a[i+2][1])
                a[i:i+2]=[(0,d-1)]
                break
        else:
            for i,(v,d) in enumerate(a):
                if v >= 10:
                    a[i:i+1] = [(v//2,d+1),((v+1)//2,d+1)]
                    break
            else:
                return a

def magnitude(a):
    stack = []
    for v,d in a:
        while stack and stack[-1][1] == d:
            v = 3*stack.pop()[0] + 2*v
            d -= 1
        stack.append((v,d))
    assert len(stack) == 1 and stack[0][1] == 0
    return stack[0][0]

numbers=[flatten(json.loads(s)) for s in Path('input.txt').read_text().splitlines() if s.strip()]
if PART == 1:
    result=numbers[0]
    for n in numbers[1:]:
        result=add(result,n)
    print(magnitude(result))
else:
    print(max(magnitude(add(a,b)) for i,a in enumerate(numbers) for j,b in enumerate(numbers) if i!=j))
