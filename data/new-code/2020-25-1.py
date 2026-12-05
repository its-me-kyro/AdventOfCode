from pathlib import Path
text = Path("input.txt").read_text().strip()
from math import isqrt
mod=20201227;a,b=map(int,text.split());m=isqrt(mod)+1
# Baby-step giant-step discrete logarithm, followed by modular exponentiation.
baby={pow(7,i,mod):i for i in range(m)};factor=pow(pow(7,m,mod),-1,mod);v=a
for j in range(m+1):
    if v in baby:
        print(pow(b,j*m+baby[v],mod));break
    v=v*factor%mod
else:raise ValueError('Public key not reachable')

