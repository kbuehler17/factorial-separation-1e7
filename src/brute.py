# brute force: for 8<=n<=N, |d|<=n, is n!+d a perfect power m^k, m,k>=2?
import sys, math
from sympy import integer_nthroot
N=int(sys.argv[1]); hits=[]
for n in range(8,N+1):
    f=math.factorial(n)
    for d in range(-n,n+1):
        x=f+d
        for k in range(2,x.bit_length()+1):
            r,ex=integer_nthroot(x,k)
            if ex and r>=2: hits.append((n,d,k)); break
print("N",N,"hits",hits)
