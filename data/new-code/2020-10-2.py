from pathlib import Path
text = Path("input.txt").read_text().strip()
from collections import Counter
nums=sorted(map(int,text.split())); nums=[0]+nums+[nums[-1]+3]
ways={0:1}
for n in nums[1:]: ways[n]=sum(ways.get(n-i,0) for i in (1,2,3))
print(ways[nums[-1]])
