from pathlib import Path
text = Path("input.txt").read_text().strip()
import argparse
parser=argparse.ArgumentParser();parser.add_argument('--preamble',type=int,default=25);k=parser.parse_args().preamble
nums=list(map(int,text.split()))
def invalid():
    for i in range(k,len(nums)):
        seen=set(); n=nums[i]
        for a in nums[i-k:i]:
            if n-a in seen: break
            seen.add(a)
        else: return n
    raise ValueError('No invalid number')
target=invalid(); prefix=0; seen={0:0}
for i,n in enumerate(nums,1):
    prefix+=n; start=seen.get(prefix-target)
    if start is not None and i-start>=2:
        seq=nums[start:i];print(min(seq)+max(seq));break
    seen.setdefault(prefix,i)
