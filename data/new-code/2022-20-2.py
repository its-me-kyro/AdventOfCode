PART=2
from pathlib import Path
nums=list(map(int,Path("input.txt").read_text().split()))
key=1 if PART==1 else 811589153
nums=[x*key for x in nums]
if nums.count(0)!=1 or len(nums)<2: raise ValueError("need at least two values and one zero")
order=list(range(len(nums)))
for _ in range(1 if PART==1 else 10):
    for i,v in enumerate(nums):
        j=order.index(i); order.pop(j); order.insert((j+v)%len(order),i)
z=order.index(nums.index(0))
print(sum(nums[order[(z+d)%len(order)]] for d in (1000,2000,3000)))
