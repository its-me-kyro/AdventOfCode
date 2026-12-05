from pathlib import Path
text = Path("input.txt").read_text().strip()
from collections import Counter
nums=sorted(map(int,text.split())); nums=[0]+nums+[nums[-1]+3]
c=Counter(b-a for a,b in zip(nums,nums[1:]));print(c[1]*c[3])
