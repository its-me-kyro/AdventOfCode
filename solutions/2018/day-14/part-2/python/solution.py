# 2018 Day 14 Part 2: Chocolate Charts
# Original story: https://adventofcode.com/2018/day/14
# Problem: Find first occurrence of input digit pattern.
# Approach: Check suffix after each appended digit or use streaming KMP.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

PART=2
text=Path("input.txt").read_text().strip()
if not text or any(c not in "0123456789" for c in text):
    raise ValueError("expected a decimal recipe input")
recipes=bytearray((3,7))
a,b=0,1
if PART==1:
    n=int(text)
    while len(recipes)<n+10:
        s=recipes[a]+recipes[b]
        if s>=10: recipes.append(1)
        recipes.append(s%10)
        a=(a+1+recipes[a])%len(recipes)
        b=(b+1+recipes[b])%len(recipes)
    print("".join(map(str,recipes[n:n+10])))
else:
    pat=bytes(int(c) for c in text)
    prefix=[0]*len(pat)
    j=0
    for i in range(1,len(pat)):
        while j and pat[i]!=pat[j]: j=prefix[j-1]
        if pat[i]==pat[j]: j+=1
        prefix[i]=j
    j=0
    i=0
    while True:
        while i<len(recipes):
            d=recipes[i]
            while j and d!=pat[j]: j=prefix[j-1]
            if d==pat[j]: j+=1
            if j==len(pat):
                print(i+1-j)
                raise SystemExit
            i+=1
        s=recipes[a]+recipes[b]
        if s>=10: recipes.append(1)
        recipes.append(s%10)
        a=(a+1+recipes[a])%len(recipes)
        b=(b+1+recipes[b])%len(recipes)
